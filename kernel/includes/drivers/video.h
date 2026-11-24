#ifndef DRIVERS_VIDEO_H
# define DRIVERS_VIDEO_H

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

/* Freestanding headers */
#include <stddef.h>
#include <stdint.h>

/* *************************************************************************** */
/* *                              PROJECT MACROS                             * */
/* *************************************************************************** */

# define VGA_WIDTH  80
# define VGA_HEIGHT 25

/* *************************************************************************** */
/* *                                  MODELS                                 * */
/* *************************************************************************** */

/* * ================================ ENUMS ================================ * */

/* The 16 colors of VGA text mode (4 bits each). */
enum vga_color {
    VGA_COLOR_BLACK = 0,
    VGA_COLOR_BLUE = 1,
    VGA_COLOR_GREEN = 2,
    VGA_COLOR_CYAN = 3,
    VGA_COLOR_RED = 4,
    VGA_COLOR_MAGENTA = 5,
    VGA_COLOR_BROWN = 6,
    VGA_COLOR_LIGHT_GREY = 7,
    VGA_COLOR_DARK_GREY = 8,
    VGA_COLOR_LIGHT_BLUE = 9,
    VGA_COLOR_LIGHT_GREEN = 10,
    VGA_COLOR_LIGHT_CYAN = 11,
    VGA_COLOR_LIGHT_RED = 12,
    VGA_COLOR_LIGHT_MAGENTA = 13,
    VGA_COLOR_YELLOW = 14,
    VGA_COLOR_WHITE = 15,
};

/* * ============================== TYPEDEFS =============================== * */

/* * ========================== STRUCTS & UNIONS =========================== * */

/* *************************************************************************** */
/* *                        GLOBAL VARIABLES (EXTERN)                        * */
/* *************************************************************************** */

/* *************************************************************************** */
/* *                                PROTOTYPES                               * */
/* *************************************************************************** */

/* Cells */
uint8_t     vga_entry_color(enum vga_color fg, enum vga_color bg);
uint16_t    vga_entry(unsigned char uc, uint8_t color);
void        vga_put_cell_at(size_t x, size_t y, uint16_t cell);
void        vga_put_entry_at(size_t x, size_t y, char c, uint8_t color);

/* Hardware cursor */
void        vga_cursor_enable(uint8_t start, uint8_t end);
void        vga_cursor_disable(void);
void        vga_cursor_move(size_t x, size_t y);

#endif /* DRIVERS_VIDEO_H */
