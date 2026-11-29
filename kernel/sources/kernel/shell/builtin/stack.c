/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
#include "kernel/shell.h"
#include "arch/i386/stack.h"

/* Freestanding headers */

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== EXTERN ================================ * */

void    shell_builtin_stack(int argc, char **argv)
{
    const struct stack_view_s   sv = stack_view();

    (void)argc;
    (void)argv;

    printk(
        "bottom=0x%x top=0x%x esp=0x%x used=%u/%u bytes\n",
        (unsigned int)sv.bottom,
        (unsigned int)sv.top,
        (unsigned int)sv.esp,
        (unsigned int)(sv.top - sv.esp),
        (unsigned int)(sv.top - sv.bottom)
    );
}
