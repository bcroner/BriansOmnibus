    .section .text.init, "ax"
    .globl _start
_start:
    csrr    a0, mhartid
    la      sp, _stack_top
    slli    t0, a0, 14
    sub     sp, sp, t0
    la      t0, trap_entry
    csrw    mtvec, t0
    li      t0, 0x600                     # mstatus.VS on (QEMU requires it)
    csrs    mstatus, t0
    bnez    a0, 1f
    la      t0, _bss_start                # hart 0 clears .bss, then releases the others
    la      t1, _bss_end
2:  bgeu    t0, t1, 3f
    sd      zero, 0(t0)
    addi    t0, t0, 8
    j       2b
3:  fence   rw, rw
    la      t0, go
    li      t1, 1
    sw      t1, 0(t0)
    j       4f
1:  la      t0, go
5:  lw      t1, 0(t0)
    beqz    t1, 5b
    fence   r, rw
4:  call    main
    csrr    t0, mhartid
    bnez    t0, 6f
    call    finish
6:  wfi
    j       6b

    .align  2
trap_entry:
    addi    sp, sp, -256
    .irp n, 1,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
    sd      x\n, (8*\n)(sp)
    .endr
    csrr    a0, mcause
    csrr    a1, mepc
    csrr    a2, mtval
    mv      a3, sp
    call    trap
    csrw    mepc, a0
    .irp n, 1,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
    ld      x\n, (8*\n)(sp)
    .endr
    addi    sp, sp, 256
    mret
    .section .data
    .align 3
go: .dword 0
