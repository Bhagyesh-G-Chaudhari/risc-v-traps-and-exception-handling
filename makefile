TOOLCHAIN ?= riscv64-unknown-elf
CC        := $(TOOLCHAIN)-gcc
OBJDUMP   := $(TOOLCHAIN)-objdump
OBJCOPY   := $(TOOLCHAIN)-objcopy

QEMU      ?= qemu-system-riscv64

SRCS      := src/start.S src/app.c
LDSCRIPT  := src/link.ld

# --- Output ---
BUILD_DIR := build
ELF       := $(BUILD_DIR)/trap_demo.elf
MAP       := $(BUILD_DIR)/trap_demo.map
DASM      := $(BUILD_DIR)/trap_demo.dump

# --- RISC-V flags ---
ARCH      := rv64imac
ABI       := lp64

CFLAGS := -march=$(ARCH) -mabi=$(ABI) -mcmodel=medany -ffreestanding -nostdlib \
          -Wall -Wextra -O2
LDFLAGS   := -T $(LDSCRIPT) -Wl,-Map=$(MAP)

.PHONY: all clean run dump

all: $(ELF) dump

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

$(ELF): $(SRCS) $(LDSCRIPT) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SRCS) $(LDFLAGS) -o $@

dump: $(ELF)
	$(OBJDUMP) -D $(ELF) > $(DASM)

run: $(ELF)
	$(QEMU) -machine virt -nographic -bios none -kernel $(ELF)

clean:
	@rm -rf $(BUILD_DIR)
