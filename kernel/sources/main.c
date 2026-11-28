/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
#include "kfs.h"
#include "arch/i386/gdt.h"
#include "kernel/printk.h"
#include "drivers/tty.h"
#include "drivers/input.h"

/* Freestanding headers */

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

/* Block until a key is pressed. */
static void wait_key(void)
{
    struct key_event    event;

    for (;;) {
        if (keyboard_poll(&event) && event.pressed)
            return;
    }
}

/* Clear the screen and print a page title. */
static void new_page(const char *title)
{
    tty_clear();
    tty_set_fg(VGA_COLOR_YELLOW);
    printk("%s\n\n", title);
    tty_set_fg(VGA_COLOR_LIGHT_GREY);
}

static void display_welcome_page(void) {
    new_page("Welcome");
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
}


/* * =============================== EXTERN ================================ * */

void    kernel_main(void)
{
    struct key_event    event;

    gdt_init();
    tty_init();

    display_welcome_page();
    wait_key();

    for (;;) {
        if (!keyboard_poll(&event) || !event.pressed)
            continue;
        if (!event.extended
            && event.scancode >= KEY_SC_F1 && event.scancode <= KEY_SC_F4)
            tty_switch_screen(event.scancode - KEY_SC_F1);
        else if (event.ascii != '\0')
            tty_putchar(event.ascii);
    }
}
