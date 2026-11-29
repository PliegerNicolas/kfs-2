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

static const enum vga_color shell_colors[SHELL_COLOR_COUNT] = {
    [SHELL_COLOR_TEXT]          = VGA_COLOR_LIGHT_GREY,
    [SHELL_COLOR_BANNER]        = VGA_COLOR_YELLOW,
    [SHELL_COLOR_PROMPT_NAME]   = VGA_COLOR_LIGHT_CYAN,
    [SHELL_COLOR_PROMPT_INFO]   = VGA_COLOR_DARK_GREY,
    [SHELL_COLOR_PROMPT_ARROW]  = VGA_COLOR_YELLOW,
    [SHELL_COLOR_ERROR]         = VGA_COLOR_LIGHT_RED,
};

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

/* * =============================== EXTERN ================================ * */

void    shell_colorize(enum shell_color_e color)
{
    tty_set_color(shell_colors[color], VGA_COLOR_BLACK);
}