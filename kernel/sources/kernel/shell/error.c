/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
#include "kernel/shell.h"

/* Freestanding headers */

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== EXTERN ================================ * */

void    shell_error(const char *fmt, ...)
{
    va_list ap;

    shell_colorize(SHELL_COLOR_ERROR);
    va_start(ap, fmt);
    vprintk(fmt, ap);
    va_end(ap);
    shell_colorize(SHELL_COLOR_TEXT);
}
