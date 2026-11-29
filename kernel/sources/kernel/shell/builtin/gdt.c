/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
#include "kernel/shell.h"
#include "arch/i386/gdt.h"

/* Freestanding headers */

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

static void seg_desc_print(size_t index, const struct seg_desc_view_s sdv)
{
    printk(
        "[%u] base=0x%x limit=0x%x attributes=0x%x flags=0x%x\n",
        (unsigned int)index,
        (unsigned int)sdv.base,
        (unsigned int)sdv.limit,
        sdv.attributes,
        sdv.flags
    );
}

/* * =============================== EXTERN ================================ * */

void    shell_builtin_gdt(int argc, char **argv)
{
    const struct gdt_view_s gdtv = gdt_view();

    (void)argc;
    (void)argv;

    for (size_t i = 0; i < gdtv.count; i++)
        seg_desc_print(i, gdt_seg_desc_view(&gdtv, i));
}
