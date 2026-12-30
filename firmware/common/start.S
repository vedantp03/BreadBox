// Runs before main: sets up the stack, the global variables and the trap handler.
// With direct boot the chip jumps straight to _entry, 8 bytes into flash.

    .section .text.entry, "ax"
    .global _entry
_entry:
    .option push
    .option norelax
    la      gp, __global_pointer$
    .option pop
    la      sp, __stack_top

    // Copy variables that start with a value from flash to RAM.
    la      a0, __data_start
    la      a1, __data_in_flash
    la      a2, __data_end
1:  bgeu    a0, a2, 2f
    lw      t0, 0(a1)
    sw      t0, 0(a0)
    addi    a0, a0, 4
    addi    a1, a1, 4
    j       1b

    // Clear the ones that start at zero.
2:  la      a0, __bss_start
    la      a1, __bss_end
3:  bgeu    a0, a1, 4f
    sw      zero, 0(a0)
    addi    a0, a0, 4
    j       3b

4:  la      t0, _traps
    csrw    mtvec, t0
    call    main
    // main never returns in these programs. If it does, stop here.
5:  j       5b

    // The C3 wants this table on a 256-byte boundary, with one jump for each kind of trap.
    .section .text.traps, "ax"
    .balign 256
_traps:
    .option push
    .option norvc
    .rept 32
    j       _stop
    .endr
    .option pop
_stop:
    j       _stop
