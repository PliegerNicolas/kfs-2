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

static void shell_init(struct shell_session_s *session)
{
    if (session->initialized)
        return;

    shell_colorize(SHELL_COLOR_TEXT);
    tty_clear();
    shell_print_banner();
    session->initialized = true;
}

/* * =============================== EXTERN ================================ * */

void    shell_run(void)
{
    static struct shell_session_s   sessions[TTY_SCREEN_COUNT];
    struct shell_session_s          *session;

    char                            *argv[SHELL_ARGS_MAX + 1];
    int                             argc;

    while (42)
    {
        session = &sessions[tty_get_screen()];

        /* F1/F2: keep the GDT dumps, only wait for a switch or a scroll. */
        if (tty_get_screen() < SCREEN_SHELL)
        {
            shell_readline(session);
            continue;
        }

        shell_init(session);

        if (!session->prompted)
            shell_prompt(session);
        if (!shell_readline(session))
            continue;
        session->prompted = false;

        argc = shell_parseline(session->line, argv, SHELL_ARGS_MAX);
        if (argc == -1)
            shell_error("too many arguments (max %d)\n", SHELL_ARGS_MAX);
        else
            shell_exec(argc, argv);
    }
}
