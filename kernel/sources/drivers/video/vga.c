/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
#include "drivers/video.h"
#include "arch/i386/io.h"

/* Freestanding headers */

/* *************************************************************************** */
/* *                              PROJECT MACROS                             * */
/* *************************************************************************** */

#define VGA_MEMORY              0xB8000

#define VGA_CRTC_INDEX          0x3D4
#define VGA_CRTC_DATA           0x3D5

#define VGA_REG_CURSOR_START    0x0A
#define VGA_REG_CURSOR_END      0x0B
#define VGA_REG_CURSOR_HIGH     0x0E
#define VGA_REG_CURSOR_LOW      0x0F

#define VGA_CURSOR_DISABLE_BIT  0x20

/* *************************************************************************** */
/* *                                CONSTANTS                                * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

static volatile uint16_t *const vga_buffer = (volatile uint16_t *)VGA_MEMORY;

/* *************************************************************************** */
/* *                             GLOBAL VARIABLES                            * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

/* Write a value to a CRTC register. */
static void vga_crtc_write(uint8_t reg, uint8_t value)
{
    outb(VGA_CRTC_INDEX, reg);
    outb(VGA_CRTC_DATA, value);
}

/* Read a value from a CRTC register. */
static uint8_t  vga_crtc_read(uint8_t reg)
{
    outb(VGA_CRTC_INDEX, reg);
    return inb(VGA_CRTC_DATA);
}

/* * =============================== EXTERN ================================ * */

/* Create a color value from foreground and background colors. */
uint8_t     vga_entry_color(enum vga_color fg, enum vga_color bg)
{
    return fg | bg << 4;
}

/* Create a VGA entry from a character and a color. */
uint16_t    vga_entry(unsigned char uc, uint8_t color)
{
    return (uint16_t)uc | (uint16_t)color << 8;
}

/* Write a cell to the VGA buffer at a given position. */
void        vga_put_cell_at(size_t x, size_t y, uint16_t cell)
{
    vga_buffer[y * VGA_WIDTH + x] = cell;
}

/* Write a VGA entry to the VGA buffer at a given position. */
void        vga_put_entry_at(size_t x, size_t y, char c, uint8_t color)
{
    vga_put_cell_at(x, y, vga_entry(c, color));
}

/* Enable the VGA cursor. */
void        vga_cursor_enable(uint8_t start, uint8_t end)
{
    vga_crtc_write(VGA_REG_CURSOR_START,
        (vga_crtc_read(VGA_REG_CURSOR_START) & 0xC0) | (start & 0x1F));
    vga_crtc_write(VGA_REG_CURSOR_END,
        (vga_crtc_read(VGA_REG_CURSOR_END) & 0xE0) | (end & 0x1F));
}

/* Disable the VGA cursor. */
void        vga_cursor_disable(void)
{
    vga_crtc_write(VGA_REG_CURSOR_START, VGA_CURSOR_DISABLE_BIT);
}

/* Move the VGA cursor to a given position. */
void        vga_cursor_move(size_t x, size_t y)
{
    const uint16_t  pos = (uint16_t)(y * VGA_WIDTH + x);

    vga_crtc_write(VGA_REG_CURSOR_LOW, (uint8_t)(pos & 0xFF));
    vga_crtc_write(VGA_REG_CURSOR_HIGH, (uint8_t)(pos >> 8));
}
