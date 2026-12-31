/* BriansOmnibus M-mode boot check. The same ELF runs on QEMU's virt machine and on the SoC RTL.
 *
 * Every hart initialises its boot state and programs the CSRs it has; CSRs a machine lacks
 * (0x7C0 on QEMU, the delegation CSRs on the M-only RTL core) trap and are skipped.
 * Hart 0 waits for all four harts, checks their state and reports through the UART and the
 * test finisher. It then stops: it does not load an operating system. */
    .equ NHARTS, 4
    .section .text.init, "ax"
    .globl _start
_start:
    la      t0, skip_missing_csr
    csrw    mtvec, t0
    csrr    s0, mhartid
    li      t0, NHARTS
    bgeu    s0, t0, park
    la      sp, _stack_top              /* 16 KB of stack per hart */
    slli    t1, s0, 14
    sub     sp, sp, t1

    la      s1, boot_state              /* 64 bytes of state per hart */
    slli    t1, s0, 6
    add     s1, s1, t1
    csrw    mscratch, zero              /* skip_missing_csr sets this */
    mv      a0, s1
    mv      a1, s0
    call    omnibus_opensbi_early_init  /* writes CSR 0x7C0 */
    csrr    t2, mscratch
    seqz    t2, t2
    sd      t2, 56(s1)                  /* 1 = CSR 0x7C0 exists */

    ld      t2, 16(s1)
    csrw    medeleg, t2
    ld      t2, 24(s1)
    csrw    mideleg, t2
    ld      t2, 32(s1)
    csrw    mcounteren, t2

    fence   rw, rw
    la      t0, harts_up
    li      t1, 1
    amoadd.w.aqrl zero, t1, (t0)
    bnez    s0, park

    li      t2, 20000000                /* hart 0: wait for the others, but not for ever */
1:  lw      t1, 0(t0)
    li      t3, NHARTS
    beq     t1, t3, 2f
    addi    t2, t2, -1
    bnez    t2, 1b
    la      a0, msg_missing
    li      s2, 1
    j       report

2:  fence   r, rw
    /* hart 1 must have asked for TSO, the others for RVWMO */
    la      s1, boot_state
    li      t0, 0
    li      s2, 2
    la      a0, msg_state
3:  slli    t1, t0, 6
    add     t1, t1, s1
    lw      t2, 0(t1)
    bne     t2, t0, report
    ld      t2, 8(t1)
    xori    t3, t0, 1
    seqz    t3, t3
    bne     t2, t3, report
    addi    t0, t0, 1
    li      t4, NHARTS
    bne     t0, t4, 3b
    ld      t2, 56(s1)
    la      a0, msg_with_csr
    li      s2, 0
    beqz    t2, 4f
    csrr    t3, 0x7c0                   /* hart 0 itself runs weakly ordered */
    beqz    t3, report
    la      a0, msg_state
    li      s2, 3
    j       report
4:  la      a0, msg_without_csr

report:
    li      t5, 0x10000000              /* 16550 UART */
5:  lbu     t0, 0(a0)
    beqz    t0, 6f
    sb      t0, 0(t5)
    addi    a0, a0, 1
    j       5b
6:  li      t0, 0x5555                  /* finisher: pass */
    beqz    s2, 7f
    slli    t0, s2, 16                  /* finisher: fail, code in the upper half */
    li      t1, 0x3333
    or      t0, t0, t1
7:  li      t1, 0x100000
    sw      t0, 0(t1)
park:
    wfi
    j       park

    .align  2
skip_missing_csr:                       /* only illegal-instruction traps are expected */
    csrw    mscratch, t0
    csrr    t0, mcause
    addi    t0, t0, -2
    bnez    t0, park
    csrr    t0, mepc
    addi    t0, t0, 4
    csrw    mepc, t0
    csrr    t0, mscratch
    csrwi   mscratch, 1
    mret

    .section .rodata
msg_with_csr:    .asciz "[PASS] BriansOmnibus firmware: 4 harts up, CSR 0x7C0 present\n"
msg_without_csr: .asciz "[PASS] BriansOmnibus firmware: 4 harts up, CSR 0x7C0 absent (standard RISC-V machine)\n"
msg_missing:     .asciz "[FAIL] BriansOmnibus firmware: not all harts arrived\n"
msg_state:       .asciz "[FAIL] BriansOmnibus firmware: wrong boot state\n"

    .section .bss
    .align  6
    .globl boot_state
boot_state: .space 64 * NHARTS
    .section .data
    .align  3
harts_up: .word 0
