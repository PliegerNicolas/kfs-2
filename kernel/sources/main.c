/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
#include "arch/i386/gdt.h"
#include "drivers/input.h"
#include "drivers/tty.h"
#include "kernel/shell.h"

/* Freestanding headers */

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

/* Lines moved by Page Up / Page Down: one screen, minus one line kept for context. */
#define SCROLL_PAGE_LINES   (VGA_HEIGHT - 1)

/* Screen (F1..F4) that shows each dump. */
#define SCREEN_GRUB_GDT     0
#define SCREEN_KFS_GDT      1

/* Print the key help at the bottom of a screen. */
static void print_help(void)
{
    tty_set_fg(VGA_COLOR_DARK_GREY);
    printk("\n F1 GRUB GDT | F2 KFS-2 GDT | Up/Down: 1 line | PgUp/PgDn: 1 page\n");
    tty_set_fg(VGA_COLOR_LIGHT_GREY);
}

/* Print a status line: green when it went fine. */
static void print_status(const char *msg)
{
    tty_set_fg(VGA_COLOR_LIGHT_GREEN);
    printk("\n%s\n", msg);
    tty_set_fg(VGA_COLOR_LIGHT_GREY);
}

/**
 * Let the user browse the dumps: F1/F2 switch screens, the arrows scroll by
 * one line and Page Up / Page Down by one page. Never returns.
 * @warning Busy loop (no IDT yet, so no `hlt`-based waiting).
 */
static void browse_loop(void)
{
    struct key_event    event;

    while (42)
    {
        if (!keyboard_poll(&event) || !event.pressed)
        {
            __asm__ volatile ("pause");
            continue;
        }
        if (!event.extended && event.scancode == KEY_SC_F1)
            tty_switch_screen(SCREEN_GRUB_GDT);
        else if (!event.extended && event.scancode == KEY_SC_F2)
            tty_switch_screen(SCREEN_KFS_GDT);
        else if (!event.extended)
            continue;
        else if (event.scancode == KEY_SC_ARROW_UP)
            tty_scroll_back(1);
        else if (event.scancode == KEY_SC_ARROW_DOWN)
            tty_scroll_forward(1);
        else if (event.scancode == KEY_SC_PAGE_UP)
            tty_scroll_back(SCROLL_PAGE_LINES);
        else if (event.scancode == KEY_SC_PAGE_DOWN)
            tty_scroll_forward(SCROLL_PAGE_LINES);
    }
}

/* * =============================== EXTERN ================================ * */

void kernel_main(void)
{
    tty_init();

    /* F1: the GDT GRUB left us, before we touch anything. */
    tty_switch_screen(SCREEN_GRUB_GDT);
    gdt_debug_dump("GRUB GDT (before gdt_init)");
    print_help();

    gdt_init();

    /* F2: our GDT, once loaded and the segment registers reloaded. */
    tty_switch_screen(SCREEN_KFS_GDT);
    gdt_debug_dump("KFS-2 GDT (after gdt_init)");
    print_status("GDT initialization completed!");
    print_help();

    tty_switch_screen(SCREEN_GRUB_GDT);
    browse_loop();
}
