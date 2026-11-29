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

/* * =============================== EXTERN ================================ * */

void    shell_prompt(struct shell_session_s *session)
{
    shell_colorize(SHELL_COLOR_PROMPT_NAME);
    printk("kfs");
    shell_colorize(SHELL_COLOR_PROMPT_INFO);
    printk("[%u]", (unsigned int)(tty_get_screen() + 1));
    shell_colorize(SHELL_COLOR_PROMPT_ARROW);
    printk(" \xAF ");
    shell_colorize(SHELL_COLOR_TEXT);

    session->prompted = true;
}
