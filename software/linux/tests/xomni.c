// X-Omnibus state under Linux: is every program's own flags, memory ordering, vector registers,
// vl and vtype intact across preemption, signals, fork and exec, and does nothing leak?
//   xomni [workers] [rounds]        prints one [PASS] or [FAIL] line; exit status 0 or 1
#define _GNU_SOURCE
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>

struct state { uint64_t mode, flags, vl, vtype; uint8_t v[32][64]; } __attribute__((aligned(64)));
static volatile sig_atomic_t ticks;
static uint64_t seed;
static uint64_t rnd(void) { seed ^= seed >> 12; seed ^= seed << 25; seed ^= seed >> 27; return seed * 0x2545F4914F6CDD1Dull; }

#define ALL(X) X(0) X(1) X(2) X(3) X(4) X(5) X(6) X(7) X(8) X(9) X(10) X(11) X(12) X(13) X(14) X(15) X(16) X(17) X(18) X(19) X(20) \
               X(21) X(22) X(23) X(24) X(25) X(26) X(27) X(28) X(29) X(30) X(31)
#define ST(n) "vse8.v v" #n ", (t0)\n addi t0, t0, 64\n"
#define LD(n) "vle8.v v" #n ", (t0)\n addi t0, t0, 64\n"
#define E8 "vsetvli t1, x0, e8, m1, ta, ma\n"
#define V(...) ".option push\n.option arch, +v\n" __VA_ARGS__ ".option pop\n"

// Load everything, spin, store everything: no C code, so no compiler, touches the state in between.
static void hold(const struct state *in, struct state *out, uint64_t spin) {
    __asm__ volatile(V("mv t0, %[iv]\n" E8 ALL(LD) "vsetvl x0, %[vl], %[vt]\n"
        "csrw 0x800, %[m]\n csrw 0x801, %[f]\n"
        "1: addi %[spin], %[spin], -1\n bnez %[spin], 1b\n"
        "csrr %[om], 0x800\n csrr %[of], 0x801\n csrr %[ovl], vl\n csrr %[ovt], vtype\n"
        "mv t0, %[ov]\n" E8 ALL(ST))
        : [spin] "+&r"(spin), [om] "=&r"(out->mode), [of] "=&r"(out->flags), [ovl] "=&r"(out->vl), [ovt] "=&r"(out->vtype)
        : [iv] "r"(in->v), [ov] "r"(out->v), [vl] "r"(in->vl), [vt] "r"(in->vtype), [m] "r"(in->mode), [f] "r"(in->flags) : "t0", "t1", "memory");
}
static void look(struct state *out) {
    __asm__ volatile(V("csrr %[om], 0x800\n csrr %[of], 0x801\n csrr %[ovl], vl\n csrr %[ovt], vtype\n mv t0, %[ov]\n" E8 ALL(ST))
        : [om] "=&r"(out->mode), [of] "=&r"(out->flags), [ovl] "=&r"(out->vl), [ovt] "=&r"(out->vtype) : [ov] "r"(out->v) : "t0", "t1", "memory");
}
static void fill(struct state *s) {
    uint64_t sew = rnd() & 3;
    s->mode = rnd() & 1; s->flags = rnd() & 31; s->vtype = sew << 3 | (rnd() & 1) << 6 | (rnd() & 1) << 7; s->vl = rnd() % ((64 >> sew) + 1);
    for (int i = 0; i < 32; ++i) for (int k = 0; k < 64; k += 8) { uint64_t x = rnd(); memcpy(&s->v[i][k], &x, 8); }
}
static const char *differ(const struct state *a, const struct state *b) {
    if (a->mode != b->mode) return "memory ordering";
    if (a->flags != b->flags) return "flags";
    if (a->vl != b->vl || a->vtype != b->vtype) return "vl or vtype";
    return memcmp(a->v, b->v, sizeof a->v) ? "vector registers" : NULL;
}
static void die(const char *when, const char *what) { printf("[FAIL] %s: %s\n", when, what); fflush(stdout); _exit(1); }

static void on_tick(int sig) {                 // overwrites everything the interrupted code was using
    static struct state junk, back;
    (void)sig;
    fill(&junk); hold(&junk, &back, 1);
    const char *d = differ(&junk, &back); if (d) die("inside a signal handler", d);
    ++ticks;
}

int main(int argc, char **argv) {
    if (argc == 2 && !strcmp(argv[1], "fresh")) {        // started by exec from a program full of state
        struct state now, zero; memset(&zero, 0, sizeof zero); zero.vtype = 1ull << 63;
        look(&now);
        const char *d = differ(&zero, &now); if (d) die("a new program sees old state", d);
        return 0;
    }
    int workers = argc > 1 ? atoi(argv[1]) : 3, rounds = argc > 2 ? atoi(argv[2]) : 8, bad = 0, status;
    static struct state want, got;
    for (int w = 0; w < workers; ++w) if (fork() == 0) {
        seed = 0x9E3779B97F4A7C15ull * (uint64_t)(w + 1);
        struct sigaction sa; memset(&sa, 0, sizeof sa); sa.sa_handler = on_tick;
        struct itimerval it = {{0, 30000}, {0, 30000}};
        if (w & 1) { sigaction(SIGALRM, &sa, NULL); setitimer(ITIMER_REAL, &it, NULL); }        // half of them also take signals
        for (int r = 0; r < rounds || ((w & 1) && ticks < 3); ++r) {
            sigset_t s; sigemptyset(&s); sigaddset(&s, SIGALRM);
            sigprocmask(SIG_BLOCK, &s, NULL); fill(&want); sigprocmask(SIG_UNBLOCK, &s, NULL);     // rnd() is shared with the handler
            hold(&want, &got, 60000);                      // longer than a time slice
            const char *d = differ(&want, &got); if (d) die(w & 1 ? "preempted and interrupted by signals" : "preempted", d);
        }
        it.it_value.tv_usec = it.it_interval.tv_usec = 0; setitimer(ITIMER_REAL, &it, NULL);
        // a child of fork starts with the same state, and changing it does not change the parent's
        fill(&want); hold(&want, &got, 1);
        __asm__ volatile(V("vsetvl x0, %0, %1\n") :: "r"(want.vl), "r"(want.vtype));
        pid_t c = fork();
        if (c == 0) {
            look(&got); const char *d = differ(&want, &got); if (d) die("after fork, in the child", d);
            seed ^= 77; fill(&want); hold(&want, &got, 1000);
            execl(argv[0], argv[0], "fresh", (char *)NULL); die("exec", argv[0]);
        }
        look(&got); const char *d = differ(&want, &got); if (d) die("after fork, in the parent", d);
        if (waitpid(c, &status, 0) != c || status) _exit(1);
        _exit(0);
    }
    for (int w = 0; w < workers; ++w) { wait(&status); if (status) ++bad; }
    if (bad) { printf("[FAIL] %d of %d workers\n", bad, workers); return 1; }
    printf("[PASS] X-Omnibus state survives preemption, signals, fork and exec (%d workers, %d rounds)\n", workers, rounds);
    return 0;
}
