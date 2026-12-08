/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
#include "kernel/shell.h"
#include "arch/i386/gdt.h"

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* Print the key help at the bottom of a screen. */
static void print_help(void)
{
	tty_set_fg(VGA_COLOR_DARK_GREY);
	printk("\n F1 GRUB GDT | F2 KFS-2 GDT | F3 shell | Up/Down: 1 line | PgUp/PgDn: 1 page\n");
	tty_set_fg(VGA_COLOR_LIGHT_GREY);
}

/* Print a status line: green when it went fine. */
static void print_status(const char *msg)
{
	tty_set_fg(VGA_COLOR_LIGHT_GREEN);
	printk("\n%s\n", msg);
	tty_set_fg(VGA_COLOR_LIGHT_GREY);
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

	/* F3: the shell. */
	tty_switch_screen(SCREEN_SHELL);
	shell_run();

}
