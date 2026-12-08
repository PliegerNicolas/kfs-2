/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
#include "drivers/tty.h"
#include "drivers/video.h"
#include "lib.h"

/* Freestanding headers */

/* *************************************************************************** */
/* *                              PROJECT MACROS                             * */
/* *************************************************************************** */

#define TTY_DEFAULT_FG      VGA_COLOR_LIGHT_GREY
#define TTY_DEFAULT_BG      VGA_COLOR_BLACK
#define TTY_CURSOR_START    14
#define TTY_CURSOR_END      15
#define TTY_TAB_WIDTH       4

/* Lines kept per screen: the VGA_HEIGHT live lines plus the scrollback. */
#define TTY_RING_LINES      (VGA_HEIGHT + TTY_SCROLLBACK_LINES)

/* *************************************************************************** */
/* *                                  MODELS                                 * */
/* *************************************************************************** */

/* * ========================== STRUCTS & UNIONS =========================== * */

/**
 * Everything that belongs to one screen.
 *
 * `lines` is a ring buffer: the live screen (what the shell writes to) is the
 * VGA_HEIGHT lines starting at `top`, and the `history` lines just before it
 * are the scrollback. When the live screen scrolls, `top` moves forward and the
 * line that leaves the screen becomes the newest history line. Once the ring
 * is full, the oldest history line is overwritten by the new bottom line.
 *
 * `view` is how many lines the display is scrolled back (0: live screen).
 */
struct tty_screen {
    uint16_t    lines[TTY_RING_LINES][VGA_WIDTH];
    size_t      top;        /* Ring index of the live screen's first line. */
    size_t      history;    /* Scrollback lines available, at most TTY_SCROLLBACK_LINES. */
    size_t      view;       /* Lines scrolled back, at most `history`. */
    size_t      row;        /* Cursor row, on the live screen. */
    size_t      column;     /* Cursor column. */
    uint8_t     color;
};

/* *************************************************************************** */
/* *                             GLOBAL VARIABLES                            * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

/* The array of all TTY screens. */
static struct tty_screen    g_screens[TTY_SCREEN_COUNT];

/* The index of the active screen. */
static size_t               g_active;

/* Pointer to the current screen. */
static struct tty_screen    *g_tty = &g_screens[0];  /* The active screen. */

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

/* Get the line displayed at row y of the live screen, scrolled back by `back` lines. */
static uint16_t *tty_line(size_t y, size_t back)
{
    return g_tty->lines[(g_tty->top + TTY_RING_LINES - back + y) % TTY_RING_LINES];
}

/* Write a cell of the live screen, and show it if the live screen is displayed. */
static void tty_put_cell(size_t x, size_t y, uint16_t cell)
{
    tty_line(y, 0)[x] = cell;
    if (g_tty->view == 0)
        vga_put_cell_at(x, y, cell);
}

/* Redraw the entire TTY screen, as seen from the current view. */
static void tty_redraw(void)
{
    for (size_t y = 0; y < VGA_HEIGHT; y++) {
        const uint16_t  *line = tty_line(y, g_tty->view);

        for (size_t x = 0; x < VGA_WIDTH; x++)
            vga_put_cell_at(x, y, line[x]);
    }
}

/* Update the cursor: shown on the live screen, hidden while viewing the scrollback. */
static void tty_update_cursor(void)
{
    if (g_tty->view != 0) {
        vga_cursor_disable();
        return;
    }
    vga_cursor_enable(TTY_CURSOR_START, TTY_CURSOR_END);
    vga_cursor_move(g_tty->column, g_tty->row);
}

/* Clear a line of the live screen. */
static void tty_clear_line(size_t y)
{
    const uint16_t  blank = vga_entry(' ', g_tty->color);
    uint16_t        *line = tty_line(y, 0);

    for (size_t x = 0; x < VGA_WIDTH; x++)
        line[x] = blank;
}

/* Reset a screen to an empty live screen with no scrollback. */
static void tty_reset(void)
{
    g_tty->top = 0;
    g_tty->history = 0;
    g_tty->view = 0;
    g_tty->row = 0;
    g_tty->column = 0;
    for (size_t y = 0; y < VGA_HEIGHT; y++)
        tty_clear_line(y);
}

/* Scroll the live screen up by one line: its first line goes to the scrollback. */
static void tty_scroll(void)
{
    g_tty->top = (g_tty->top + 1) % TTY_RING_LINES;
    if (g_tty->history < TTY_SCROLLBACK_LINES)
        g_tty->history++;
    tty_clear_line(VGA_HEIGHT - 1);
    tty_redraw();
}

/* Move the cursor to the next line. */
static void tty_newline(void)
{
    g_tty->column = 0;
    if (g_tty->row + 1 < VGA_HEIGHT)
        g_tty->row++;
    else
        tty_scroll();
}

/* Set how many lines the display is scrolled back, clamped to the scrollback. */
static void tty_set_view(size_t view)
{
    if (view > g_tty->history)
        view = g_tty->history;
    if (view == g_tty->view)
        return;
    g_tty->view = view;
    tty_redraw();
    tty_update_cursor();
}

/* Remove the character before the cursor. */
static void tty_backspace(void)
{
    if (g_tty->column > 0)
        g_tty->column--;
    else if (g_tty->row > 0) {
        g_tty->row--;
        g_tty->column = VGA_WIDTH - 1;
    } else
        return;
    tty_put_cell(g_tty->column, g_tty->row, vga_entry(' ', g_tty->color));
}

/* Put a printable character on the TTY screen. */
static void tty_put_printable(char c)
{
    tty_put_cell(g_tty->column, g_tty->row, vga_entry(c, g_tty->color));
    if (++g_tty->column == VGA_WIDTH)
        tty_newline();
}

/* * =============================== EXTERN ================================ * */

/* Initialize the TTY subsystem. */
void    tty_init(void)
{
    for (size_t i = 0; i < TTY_SCREEN_COUNT; i++) {
        g_tty = &g_screens[i];
        tty_set_color(TTY_DEFAULT_FG, TTY_DEFAULT_BG);
        tty_reset();
    }
    g_active = 0;
    g_tty = &g_screens[0];
    tty_redraw();
    tty_update_cursor();
}

/* Clear the entire TTY screen, scrollback included. */
void    tty_clear(void)
{
    tty_reset();
    tty_redraw();
    tty_update_cursor();
}

/* Scroll the display back (towards older lines) by up to `lines` lines. */
void    tty_scroll_back(size_t lines)
{
    tty_set_view(g_tty->view + lines);
}

/* Scroll the display forward (towards the live screen) by up to `lines` lines. */
void    tty_scroll_forward(size_t lines)
{
    tty_set_view(g_tty->view > lines ? g_tty->view - lines : 0);
}

/* Return the display to the live screen. */
void    tty_scroll_reset(void)
{
    tty_set_view(0);
}

/* Switch the active TTY screen. */
void    tty_switch_screen(size_t index)
{
    if (index >= TTY_SCREEN_COUNT || index == g_active)
        return;
    g_active = index;
    g_tty = &g_screens[index];
    tty_redraw();
    tty_update_cursor();
}

/* Get the index of the active TTY screen. */
size_t  tty_get_screen(void)
{
    return g_active;
}

/* Set the color of the TTY screen. */
void    tty_set_color(enum vga_color fg, enum vga_color bg)
{
    g_tty->color = vga_entry_color(fg, bg);
}

/* Set the foreground color of the TTY screen. */
void    tty_set_fg(enum vga_color fg)
{
    tty_set_color(fg, tty_get_bg());
}

/* Set the background color of the TTY screen. */
void    tty_set_bg(enum vga_color bg)
{
    tty_set_color(tty_get_fg(), bg);
}

/* Get the foreground color of the TTY screen. */
enum vga_color  tty_get_fg(void)
{
    return (enum vga_color)(g_tty->color & 0x0F);
}

/* Get the background color of the TTY screen. */
enum vga_color  tty_get_bg(void)
{
    return (enum vga_color)((g_tty->color >> 4) & 0x0F);
}

/* Put a character on the TTY screen. */
void    tty_putchar(char c)
{
    tty_scroll_reset();
    if (c == '\n')
        tty_newline();
    else if (c == '\b')
        tty_backspace();
    else if (c == '\t') {
        do
            tty_put_printable(' ');
        while (g_tty->column % TTY_TAB_WIDTH != 0);
    } else
        tty_put_printable(c);
    tty_update_cursor();
}

/* Write data to the TTY screen. */
void    tty_write(const char *data, size_t size)
{
    for (size_t i = 0; i < size; i++)
        tty_putchar(data[i]);
}

/* Write a null-terminated string to the TTY screen. */
void    tty_writestring(const char *data)
{
    tty_write(data, strlen(data));
}
