/* start.S (RV64) */
.option norvc
.section .text
.global _start
.extern main
.extern trap_handler_c

.equ UART0, 0x10000000

_start:
  /* set up stack */
  la   sp, _stack_top

  /* mtvec = trap_entry (direct mode) */
  la   t0, trap_entry
  csrw mtvec, t0

  /* enable machine interrupts globally (optional; exceptions work regardless) */
  li   t0, 0x8            /* MSTATUS.MIE */
  csrs mstatus, t0

  /* jump to C main */
  call main

1: wfi
   j 1b

/* Trap entry: save minimal context and call C handler */
.align 4
trap_entry:
  addi sp, sp, -16*8
  sd   ra,  0*8(sp)
  sd   t0,  1*8(sp)
  sd   t1,  2*8(sp)
  sd   t2,  3*8(sp)
  sd   a0,  4*8(sp)
  sd   a1,  5*8(sp)
  sd   a2,  6*8(sp)
  sd   a3,  7*8(sp)
  sd   a4,  8*8(sp)
  sd   a5,  9*8(sp)
  sd   a6, 10*8(sp)
  sd   a7, 11*8(sp)
  sd   t3, 12*8(sp)
  sd   t4, 13*8(sp)
  sd   t5, 14*8(sp)
  sd   t6, 15*8(sp)

  call trap_handler_c

  ld   ra,  0*8(sp)
  ld   t0,  1*8(sp)
  ld   t1,  2*8(sp)
  ld   t2,  3*8(sp)
  ld   a0,  4*8(sp)
  ld   a1,  5*8(sp)
  ld   a2,  6*8(sp)
  ld   a3,  7*8(sp)
  ld   a4,  8*8(sp)
  ld   a5,  9*8(sp)
  ld   a6, 10*8(sp)
  ld   a7, 11*8(sp)
  ld   t3, 12*8(sp)
  ld   t4, 13*8(sp)
  ld   t5, 14*8(sp)
  ld   t6, 15*8(sp)
  addi sp, sp, 16*8

  mret
