/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
#include "kernel/shell.h"
#include "kfs.h"

/* Freestanding headers */

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== EXTERN ================================ * */

void    shell_builtin_shutdown(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    shell_builtin_clear(1, (char *[]){ "clear", NULL });
    printk("Shutting down Kernel...\n");
    // kernel_shutdown();
}
