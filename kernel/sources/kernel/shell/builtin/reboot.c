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

void    shell_builtin_reboot(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    shell_builtin_clear(1, (char *[]){ "clear", NULL });
    printk("Rebooting Kernel...\n");
    // kernel_reboot();
}
