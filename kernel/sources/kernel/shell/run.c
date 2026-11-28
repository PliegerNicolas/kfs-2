/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
#include "kernel/shell.h"

/* Freestanding headers */

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

static void shell_print_banner(void)
{
    shell_colorize(SHELL_COLOR_BANNER);
    printk("         _                  _         _\n");
    printk("        /\\_\\               /\\ \\      / /\\\n");
    printk("       / / /  _           /  \\ \\    / /  \\\n");
    printk("      / / /  /\\_\\        / /\\ \\ \\  / / /\\ \\__\n");
    printk("     / / /__/ / /       / / /\\ \\_\\/ / /\\ \\___\\\n");
    printk("    / /\\_____/ /       / /_/_ \\/_/\\ \\ \\ \\/___/\n");
    printk("   / /\\_______/       / /____/\\    \\ \\ \\\n");
    printk("  / / /\\ \\ \\         / /\\____\\/_    \\ \\ \\\n");
    printk(" / / /  \\ \\ \\   _   / / /_    /_/\\__/ / /_\n");
    printk("/ / /    \\ \\ \\ /\\_\\/ / //\\_\\  \\ \\/___/ //\\_\\\n");
    printk("\\/_/      \\_\\_\\\\/_/\\/_/ \\/_/   \\_____\\/ \\/_/\n");
    printk("\n");
    shell_colorize(SHELL_COLOR_TEXT);
}

static void shell_init(void)
{
    shell_colorize(SHELL_COLOR_TEXT);
    tty_clear();
    shell_print_banner();
}

/* * =============================== EXTERN ================================ * */

#include "lib.h"

void    shell_run(void)
{
    static char             line[SHELL_LINE_MAX];
    char                    *argv[SHELL_ARGS_MAX + 1];
    int                     argc;

    shell_init();

    while (42)
    {
        shell_prompt();
        shell_readline(line, sizeof(line));
        argc = shell_parseline(line, argv, SHELL_ARGS_MAX);

        if (argc == -1)
            shell_error("too many arguments (max %d)\n", SHELL_ARGS_MAX);
        else
            shell_exec(argc, argv);
    }
}
