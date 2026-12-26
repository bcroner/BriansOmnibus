/* BriansOmnibus Bare-Metal M-Mode Zero-Stage Boot Entry (RV64GC + X-Omnibus) */
.section .text.init
.globl _start

_start:
    /* Read mhartid (0..3) and carve 16KB per-hart stack below _stack_top */
    csrr    t0, mhartid
    la      sp, _stack_top
    slli    t1, t0, 14
    sub     sp, sp, t1

    /* Allocate 64-byte omnibus_opensbi_boot_state_t frame on stack */
    addi    sp, sp, -64
    mv      a0, sp
    mv      a1, t0
    call    omnibus_opensbi_early_init

    /* Program hardware medeleg & mideleg CSRs from initialized boot state */
    ld      t2, 16(sp)
    csrw    medeleg, t2
    ld      t3, 24(sp)
    csrw    mideleg, t3
    ld      t4, 32(sp)
    csrw    mcounteren, t4

    /* Park secondary harts in WFI loop; Hart 0 proceeds to S-mode payload */
    bnez    t0, .Lsecondary_wfi

.Lprimary_ready:
    wfi
    j       .Lprimary_ready

.Lsecondary_wfi:
    wfi
    j       .Lsecondary_wfi
