#ifndef KERNEL_SHELL_H
# define KERNEL_SHELL_H

/* *************************************************************************** */
/* *                              FEATURE MACROS                             * */
/* *************************************************************************** */

/* *************************************************************************** */
/* *                           FORWARD DECLARATIONS                          * */
/* *************************************************************************** */

/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
# include "drivers/tty.h"
# include "drivers/input.h"
# include "kernel/printk.h"
#include "lib.h"

/* Freestanding headers */
#include <stdarg.h>
#include <stdbool.h>

/* *************************************************************************** */
/* *                              PROJECT MACROS                             * */
/* *************************************************************************** */

# define SHELL_LINE_MAX  128
# define SHELL_ARGS_MAX  16

/* *************************************************************************** */
/* *                                  MODELS                                 * */
/* *************************************************************************** */

/* * ================================ ENUMS ================================ * */

enum shell_color_e {
    SHELL_COLOR_TEXT,
    SHELL_COLOR_BANNER,
    SHELL_COLOR_PROMPT_NAME,
    SHELL_COLOR_PROMPT_INFO,
    SHELL_COLOR_PROMPT_ARROW,
    SHELL_COLOR_ERROR,

    SHELL_COLOR_COUNT,
};

/* * ============================== TYPEDEFS =============================== * */

typedef void    shell_builtin_fn(int argc, char **argv);

/* * ========================== STRUCTS & UNIONS =========================== * */

struct shell_builtin_s {
    const char          *name;
    const char          *help;
    shell_builtin_fn    *run;
};

struct shell_session_s {
    char    line[SHELL_LINE_MAX];
    size_t  line_length;
    bool    initialized;
    bool    prompted;
};

/* *************************************************************************** */
/* *                        GLOBAL VARIABLES (EXTERN)                        * */
/* *************************************************************************** */

/* *************************************************************************** */
/* *                                PROTOTYPES                               * */
/* *************************************************************************** */

void                            shell_colorize(enum shell_color_e color);
void                            shell_error(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
void                            shell_prompt(struct shell_session_s *session);
bool                            shell_readline(struct shell_session_s *session);
int                             shell_parseline(char *line, char **tokens, int max_tokens);
void                            shell_exec(int argc, char **argv);
void                            shell_run(void);

const struct shell_builtin_s    *shell_builtin_find(const char *name);
const struct shell_builtin_s    *shell_builtin_get(size_t index);
shell_builtin_fn                shell_builtin_help;
shell_builtin_fn                shell_builtin_clear;
shell_builtin_fn                shell_builtin_reboot;
shell_builtin_fn                shell_builtin_shutdown;
shell_builtin_fn                shell_builtin_halt;
shell_builtin_fn                shell_builtin_echo;
shell_builtin_fn                shell_builtin_gdt;
shell_builtin_fn                shell_builtin_stack;

#endif /* KERNEL_SHELL_H */
