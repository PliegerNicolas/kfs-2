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

static const struct shell_builtin_s shell_builtins[] = {
    { "help",       NULL,       shell_builtin_help },
    { "shutdown",   NULL,       shell_builtin_shutdown },
    { "reboot",     NULL,       shell_builtin_reboot },
    { "halt",       NULL,       shell_builtin_halt },
    { "clear",      NULL,       shell_builtin_clear },
    { "echo",       NULL,       shell_builtin_echo },
    { "gdt",        NULL,       shell_builtin_gdt },
    { "stack",      NULL,       shell_builtin_stack },
};

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== EXTERN ================================ * */

void    shell_exec(int argc, char **argv)
{
    char    *cmd;

    if (argc <= 0 || !argv)
        return;

    cmd = argv[0];
    for (size_t i = 0; i < sizeof(shell_builtins) / sizeof(*shell_builtins); i++)
    {
        if (strcmp(cmd, shell_builtins[i].name) != 0)
            continue;
        shell_builtins[i].run(argc, argv);
        return;
    }

    shell_error("%s: command not found\n", cmd);
}
