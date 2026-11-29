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
    {
        "help",
        "List builtins, or describe one: help [command]",
        shell_builtin_help,
    },
    {
        "shutdown",
        "Power off the machine",
        shell_builtin_shutdown,
    },
    {
        "reboot",
        "Restart the machine",
        shell_builtin_reboot,
    },
    {
        "halt",
        "Stop the CPU",
        shell_builtin_halt,
    },
    {
        "clear",
        "Clear the screen",
        shell_builtin_clear,
    },
    {
        "echo",
        "Print the given arguments",
        shell_builtin_echo,
    },
    {
        "gdt",
        "Print the Global Descriptor Table",
        shell_builtin_gdt,
    },
    {
        "stack",
        "Print the kernel's stack",
        shell_builtin_stack,
    },
};

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== EXTERN ================================ * */

const struct shell_builtin_s    *shell_builtin_find(const char *name)
{
    for (size_t i = 0; i < sizeof(shell_builtins) / sizeof(*shell_builtins); i++)
        if (strcmp(shell_builtins[i].name, name) == 0)
            return &shell_builtins[i];
    return NULL;
}

const struct shell_builtin_s    *shell_builtin_get(size_t index)
{
    if (index >= sizeof(shell_builtins) / sizeof(*shell_builtins))
        return NULL;
    return &shell_builtins[index];
}
