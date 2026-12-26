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

    /* Park secondary harts (1..3) in WFI loop; Hart 0 prints UART banner & signals clean boot */
    bnez    t0, .Lsecondary_wfi

    /* Print boot banner to NS16550A UART @ 0x10000000 */
    li      t5, 0x10000000
    la      t6, .Lboot_banner
.Luart_loop:
    lbu     a2, 0(t6)
    beqz    a2, .Luart_done
    sb      a2, 0(t5)
    addi    t6, t6, 1
    j       .Luart_loop

.Luart_done:
    /* Trigger SiFive Test Finisher @ 0x100000 with FINISHER_PASS (0x5555) for QEMU CI verification */
    li      t5, 0x100000
    li      t6, 0x5555
    sw      t6, 0(t5)

.Lprimary_ready:
    wfi
    j       .Lprimary_ready

.Lsecondary_wfi:
    wfi
    j       .Lsecondary_wfi

.section .rodata
.Lboot_banner:
    .asciz "[PASS] BriansOmnibus M-Mode Zero-Stage Firmware booted on 4-core SMP RV64!\n"
