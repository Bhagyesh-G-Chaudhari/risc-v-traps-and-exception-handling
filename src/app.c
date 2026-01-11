/* app.c (RV64 freestanding) */
#include <stdint.h>

#define UART0 ((volatile uint8_t*)0x10000000UL)

/* CSR helpers */
static inline uint64_t csr_read(const char* csr_name) {
  uint64_t v = 0;
  (void)csr_name;
  return v; /* unused; keep interface clean if you later expand */
}
static inline uint64_t read_mcause(void){ uint64_t v; __asm__ volatile("csrr %0, mcause":"=r"(v)); return v; }
static inline uint64_t read_mepc(void)  { uint64_t v; __asm__ volatile("csrr %0, mepc"  :"=r"(v)); return v; }
static inline uint64_t read_mtval(void) { uint64_t v; __asm__ volatile("csrr %0, mtval" :"=r"(v)); return v; }
static inline void     write_mepc(uint64_t v){ __asm__ volatile("csrw mepc, %0"::"r"(v)); }

static void uart_putc(char c) { *UART0 = (uint8_t)c; }
static void uart_puts(const char* s) { while (*s) uart_putc(*s++); }

static void uart_put_hex(uint64_t x) {
  const char* hex = "0123456789ABCDEF";
  uart_puts("0x");
  for (int i = 60; i >= 0; i -= 4) uart_putc(hex[(x >> i) & 0xF]);
}
static void uart_put_dec(uint64_t x) {
  char buf[32]; int n=0;
  if (x==0){ uart_putc('0'); return; }
  while (x && n < (int)sizeof(buf)) { buf[n++] = (char)('0' + (x % 10)); x/=10; }
  while (n--) uart_putc(buf[n]);
}

/* RISC-V cause codes (exceptions) */
enum {
  EXC_ILLEGAL_INSN = 2,
  EXC_ECALL_MMODE  = 11,
};

static volatile uint64_t g_ecall_count = 0;
static volatile uint64_t g_ill_count   = 0;

/* Called from trap_entry in start.S */
void trap_handler_c(void) {
  uint64_t mcause = read_mcause();
  uint64_t mepc   = read_mepc();
  uint64_t mtval  = read_mtval();

  uart_puts("\n[TRAP] mcause="); uart_put_hex(mcause);
  uart_puts(" mepc=");          uart_put_hex(mepc);
  uart_puts(" mtval=");         uart_put_hex(mtval);
  uart_putc('\n');

  /* Top bit indicates interrupt vs exception */
  uint64_t is_interrupt = (mcause >> 63) & 1ULL;
  uint64_t code = mcause & ((1ULL<<63)-1);

  if (!is_interrupt) {
    if (code == EXC_ECALL_MMODE) {
      g_ecall_count++;
      uart_puts("[TRAP] ECALL(M) count="); uart_put_dec(g_ecall_count); uart_putc('\n');
      write_mepc(mepc + 4); /* skip the ecall instruction */
      return;
    }
    if (code == EXC_ILLEGAL_INSN) {
      g_ill_count++;
      uart_puts("[TRAP] ILLEGAL count="); uart_put_dec(g_ill_count); uart_putc('\n');
      write_mepc(mepc + 4); /* skip the illegal instruction */
      return;
    }
  }

  uart_puts("[TRAP] Unhandled trap, halting.\n");
  while (1) { __asm__ volatile("wfi"); }
}

int main(void) {
  uart_puts("RISC-V Trap\n");
  uart_puts("Triggering ECALL...\n");
  __asm__ volatile("ecall");

  uart_puts("Triggering illegal instruction...\n");
  __asm__ volatile(".word 0x00000000"); /* illegal on RV64 */

  uart_puts("Back in main after traps. Done.\n");
  while (1) { __asm__ volatile("wfi"); }
  return 0;
}
