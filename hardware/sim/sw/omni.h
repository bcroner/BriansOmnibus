#pragma once
// Bare-metal support for programs that run on omnibus_sim and on QEMU's virt machine.
#include <stdint.h>
#include <stddef.h>
#define csr_read(c)     ({ uint64_t v_; __asm__ volatile("csrr %0, " #c : "=r"(v_)); v_; })
#define csr_write(c, v) __asm__ volatile("csrw " #c ", %0" :: "r"((uint64_t)(v)) : "memory")
#define csr_set(c, v)   __asm__ volatile("csrs " #c ", %0" :: "r"((uint64_t)(v)) : "memory")
#define csr_clear(r, v) __asm__ volatile("csrc " #r ", %0" :: "r"((uint64_t)(v)))
#define REG64(a) (*(volatile uint64_t *)(uintptr_t)(a))
#define REG32(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define SMC_STATUS   REG64(0x20000000)
#define SMC_GPA      REG64(0x20000008)
#define SMC_COUNT    REG64(0x20000010)
#define SMC_IRQ_MASK REG64(0x20000018)
#define SMC_TLB_GVA  REG64(0x20000020)
#define SMC_TLB_HPA  REG64(0x20000028)
#define SMC_TLB_CTRL REG64(0x20000030)
#define HARTS 4
void finish(int code) __attribute__((noreturn));      // 0 = pass
void put_str(const char *s);
void put_hex(uint64_t v);
#define CHECK(c) do { if (!(c)) { put_str("[FAIL] " __FILE__ ": " #c "\n"); finish(1); } } while (0)
static inline uint64_t rnd(uint64_t *s) {              // xorshift64*
    uint64_t x = *s; x ^= x >> 12; x ^= x << 25; x ^= x >> 27; *s = x;
    return x * 0x2545F4914F6CDD1Dull;
}
// Trap frame: x1..x31 as saved by crt0.S. The handler returns the pc to resume at.
uint64_t trap(uint64_t cause, uint64_t epc, uint64_t tval, uint64_t *x);
int main(int hart);                                    // every hart; hart 0's return value ends the run
