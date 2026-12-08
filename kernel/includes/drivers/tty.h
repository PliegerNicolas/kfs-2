#ifndef DRIVERS_TTY_H
# define DRIVERS_TTY_H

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
#include "drivers/video.h"

/* Freestanding headers */
#include <stddef.h>

/* *************************************************************************** */
/* *                              PROJECT MACROS                             * */
/* *************************************************************************** */

/* Number of screens available. */
# define TTY_SCREEN_COUNT       4

/* Lines kept above the live screen, per screen. */
# define TTY_SCROLLBACK_LINES   200

/* Lines moved by Page Up / Page Down: one screen, minus one line kept for context. */
# define SCROLL_PAGE_LINES   (VGA_HEIGHT - 1)

/* Role of each screen (F1..F4): two read-only GDT dumps, then the shells. */
# define SCREEN_GRUB_GDT     0
# define SCREEN_KFS_GDT      1
# define SCREEN_SHELL        2   /* First shell screen: F3 and F4 are shells. */

/* *************************************************************************** */
/* *                                  MODELS                                 * */
/* *************************************************************************** */

/* * ================================ ENUMS ================================ * */

/* * ========================== STRUCTS & UNIONS =========================== * */

/* *************************************************************************** */
/* *                        GLOBAL VARIABLES (EXTERN)                        * */
/* *************************************************************************** */

/* *************************************************************************** */
/* *                                PROTOTYPES                               * */
/* *************************************************************************** */

void            tty_init(void);
void            tty_clear(void);

void            tty_set_color(enum vga_color fg, enum vga_color bg);
void            tty_set_fg(enum vga_color fg);
void            tty_set_bg(enum vga_color bg);
enum vga_color  tty_get_fg(void);
enum vga_color  tty_get_bg(void);

void            tty_switch_screen(size_t index);
size_t          tty_get_screen(void);

void            tty_scroll_back(size_t lines);
void            tty_scroll_forward(size_t lines);
void            tty_scroll_reset(void);

void            tty_putchar(char c);
void            tty_write(const char *data, size_t size);
void            tty_writestring(const char *data);

#endif /* DRIVERS_TTY_H */
