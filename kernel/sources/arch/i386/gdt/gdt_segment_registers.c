/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
# include "arch/i386/gdt.h"

/* Freestanding headers */
# include <stdint.h>

/* *************************************************************************** */
/* *                              PROJECT MACROS                             * */
/* *************************************************************************** */

# define SEG_SELECTOR(index, ti, rpl)               \
    ((uint16_t)(((index) << 3) | (((ti) & 0x1) << 2) | ((rpl) & 0x3)))

# define SEG_REG_LOAD_CS(selector)                  \
    __asm__ volatile (                              \
        "ljmp %0, $.Lcs_reloaded_%="           "\n" \
        ".Lcs_reloaded_%=:"                    "\n" \
        \
        : : "i"(selector) : "memory"                \
    )

# define SEG_REG_LOAD(reg, selector)                \
    __asm__ volatile (                              \
        "mov %0, %%" reg                       "\n" \
        \
        : : "r"((uint16_t)(selector)) : "memory"    \
    )

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== EXTERN ================================ * */

void    gdtsr_load(void)
{
    // Macross are used to avoid compiler optimization.
    // It could could remove necessary instructions or labels.

    SEG_REG_LOAD_CS(    SEG_SELECTOR(GDT_INDEX_KERNEL_CODE,  SEG_SEL_TI_GDT, SEG_SEL_RPL0));
    SEG_REG_LOAD("ds",  SEG_SELECTOR(GDT_INDEX_KERNEL_DATA,  SEG_SEL_TI_GDT, SEG_SEL_RPL0));
    SEG_REG_LOAD("es",  SEG_SELECTOR(GDT_INDEX_KERNEL_DATA,  SEG_SEL_TI_GDT, SEG_SEL_RPL0));
    SEG_REG_LOAD("fs",  SEG_SELECTOR(GDT_INDEX_KERNEL_DATA,  SEG_SEL_TI_GDT, SEG_SEL_RPL0));
    SEG_REG_LOAD("gs",  SEG_SELECTOR(GDT_INDEX_KERNEL_DATA,  SEG_SEL_TI_GDT, SEG_SEL_RPL0));
    SEG_REG_LOAD("ss",  SEG_SELECTOR(GDT_INDEX_KERNEL_STACK, SEG_SEL_TI_GDT, SEG_SEL_RPL0));
}
