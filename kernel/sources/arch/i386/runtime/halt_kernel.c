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

/* Freestanding headers */

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

/* * =============================== EXTERN ================================ * */

[[noreturn]] void   kernel_halt(void)
{
    __asm__ volatile ("cli");
    while(42)
        __asm__ volatile ("hlt");
}
