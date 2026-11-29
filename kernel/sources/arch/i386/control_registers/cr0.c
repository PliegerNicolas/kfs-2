/**
 * Our Kernel's CR0 (control register 0) setup:
 * - Asserts what the bootloader guarantees.
 * - Sets every other flag to an explicit predictable value.
 * - Must halt the CPU if an assertion fails.
 *
 * Documentation:
 * - https://wiki.osdev.org/CPU_Registers_x86#CR0
 * - Intel SDM, Vol. 3A, section 2.5 (Control Registers).
 * - https://www.gnu.org/software/grub/manual/multiboot/multiboot.html#Machine-state
*/

/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
#include "arch/i386/control_registers.h"
#include "arch/i386/lifecycle.h"

/* Freestanding headers */
#include <stdbool.h>
#include <stdint.h>

/* *************************************************************************** */
/* *                                  MODELS                                 * */
/* *************************************************************************** */

/* * ================================ ENUMS ================================ * */

enum cr0_flags_e {
    CR0_PE  = 1u << 0,      /* Protection Enable: activates protected mode (segment privileges and limits). */
    CR0_MP  = 1u << 1,      /* Monitor Coprocessor: with CR0_TS, x87 WAIT/FWAIT raise #NM. */
    CR0_EM  = 1u << 2,      /* Emulation: x87 instructions raise #NM, MMX/SSE raise #UD. */
    CR0_TS  = 1u << 3,      /* Task Switched: any x87/MMX/SSE instruction raises #NM. */
    CR0_ET  = 1u << 4,      /* Extension Type: the FPU is 387-compatible. */
    CR0_NE  = 1u << 5,      /* Numeric Error: x87 errors raise #MF instead of legacy IRQ 13. */
    CR0_WP  = 1u << 16,     /* Write Protect: with CR0_PG, ring 0 cannot write to read-only pages either. */
    CR0_AM  = 1u << 18,     /* Alignment Mask: ring 3 can opt in to alignment checks (#AC). */
    CR0_NW  = 1u << 29,     /* Not Write-through: with CR0_CD, cache hits no longer reach memory. Without CR0_CD, #GP. */
    CR0_CD  = 1u << 30,     /* Cache Disable: the CPU stops filling new cache lines. */
    CR0_PG  = 1u << 31,     /* Paging: with CR0_PE, addresses go through page tables. */
};

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

static inline uint32_t  cr0_read(void)
{
    uint32_t    cr0_val;
    __asm__ volatile ("mov %%cr0, %0" : "=r"(cr0_val));
    return cr0_val;
}

static inline void  cr0_write(uint32_t cr0_val)
{
    __asm__ volatile ("mov %0, %%cr0" : : "r"(cr0_val) : "memory");
}

static inline void  flag_assert(uint32_t reg, uint32_t flag, bool state)
{
    if (((reg & flag) != 0) != state)
        kernel_halt();
}

static inline void  flag_set(uint32_t *reg, uint32_t flag, bool state)
{
    state ? (*reg |= flag) : (*reg &= ~flag);
}

static inline void  fpu_init(void)
{
    __asm__ volatile ("fninit");
}

/* * =============================== EXTERN ================================ * */

void    cr0_init(void)
{
    uint32_t    cr0 = cr0_read();

    /* Assert that Multiboot set these flags as specified in documentation. */
    flag_assert(cr0, CR0_PE, true);
    flag_assert(cr0, CR0_PG, false);

    /* FPU: enabled. */
    flag_set(&cr0, CR0_EM, false);
    flag_set(&cr0, CR0_TS, false);
    flag_set(&cr0, CR0_MP, true);
    flag_set(&cr0, CR0_NE, true);

    /* Memory: CPU caching on, no extra access checks. */
    flag_set(&cr0, CR0_WP, false);
    flag_set(&cr0, CR0_AM, false);
    flag_set(&cr0, CR0_NW, false);
    flag_set(&cr0, CR0_CD, false);

    cr0_write(cr0);
    fpu_init();
}
