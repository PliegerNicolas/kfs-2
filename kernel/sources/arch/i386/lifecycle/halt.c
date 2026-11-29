/**
 * Our Kernel's exit-point:
 * - Puts the CPU in its final state once the kernel has nothing left to do.
 * - Must be callable from the boot code and from C.
 * - Must never return. Only dictate a predictable final state for the CPU.
 *
 * Documentation:
 * - https://wiki.osdev.org/Bare_Bones
*/

/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
#include "arch/i386/lifecycle.h"

/* Freestanding headers */

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

static inline void  clear_interrupt_flag(void)
{
    __asm__ volatile ("cli");
}

static inline void  halt_cpu(void)
{
    __asm__ volatile ("hlt");
}

/* * =============================== EXTERN ================================ * */

__attribute__((noreturn))
void    kernel_halt(void)
{
    clear_interrupt_flag();
    while(42)
        halt_cpu();
}
