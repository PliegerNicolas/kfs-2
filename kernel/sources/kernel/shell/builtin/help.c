/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
#include "kernel/shell.h"

/* Freestanding headers */

/* *************************************************************************** */
/* *                                CONSTANTS                                * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

#define HELP_NAME_WIDTH 12

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

static void print_builtin(const struct shell_builtin_s *builtin)
{
    printk("  %s", builtin->name);
    for (size_t len = strlen(builtin->name); len < HELP_NAME_WIDTH; len++)
        printk(" ");
    printk("%s\n", builtin->help);
}

/* * =============================== EXTERN ================================ * */

void    shell_builtin_help(int argc, char **argv)
{
    const struct shell_builtin_s    *builtin;

    (void)argc;
    (void)argv;

    printk("Builtin commands:\n");
    for (size_t i = 0; (builtin = shell_builtin_get(i)); i++)
        print_builtin(builtin);
}
