# RISC-V Trap & Exception Handling

This project demonstrates **machine-mode trap and exception handling** on a bare-metal RISC-V system.  
It sets up the trap vector (`mtvec`), captures trap context in an assembly entry routine, and handles exceptions in C by decoding `mcause`, reading `mepc/mtval`, adjusting `mepc` to avoid re-trapping, then returning using `mret`.

The demo triggers:
- **ECALL** (environment call)
- **Illegal instruction** exception

Tested on **QEMU `virt`** (RV64).

---

## Files

- `start.S`  
  Startup + `trap_entry` (save/restore registers, call C handler, `mret`)
- `app.c`  
  UART/MMIO logging, CSR reads (`mcause/mepc/mtval`), exception handling logic
- `link.ld`  
  Minimal linker script (places image at `0x80000000` for QEMU virt DRAM)

---

## Prerequisites

- RISC-V bare-metal toolchain: `riscv64-unknown-elf-gcc`
- QEMU with RISC-V: `qemu-system-riscv64`

### Ubuntu / WSL (example)
```bash
sudo apt update
sudo apt install gcc-riscv64-unknown-elf qemu-system-misc
