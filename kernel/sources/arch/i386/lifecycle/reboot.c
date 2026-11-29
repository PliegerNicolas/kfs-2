/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
#include "arch/i386/lifecycle.h"

/* Freestanding headers */
#include <stdint.h>

/* *************************************************************************** */
/* *                              PROJECT MACROS                             * */
/* *************************************************************************** */

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

/** @brief Loads a null Interrupt Descriptor Table (limit 0) into the IDTR.
 *         The next interrupt then triggers a triple fault.
 *         The CPU resets on triple faults, which reboots the machine.
*/
static void triple_fault_reset(void)
{
    const uint8_t   idtr_null[6] = { 0 };

    __asm__ volatile ("cli");
    __asm__ volatile ("lidt %0" : : "m"(idtr_null));
    __asm__ volatile ("int3");
}

/* * =============================== EXTERN ================================ * */

__attribute__((noreturn))
void    kernel_reboot(void)
{
    triple_fault_reset();
    kernel_halt();
}
