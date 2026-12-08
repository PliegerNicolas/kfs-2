/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
#include "arch/i386/gdt.h"
#include "drivers/tty.h"
#include "kernel/printk.h"

/* Freestanding headers */
#include <stddef.h>
#include <stdint.h>

/* *************************************************************************** */
/* *                             PROJECT MACROS                              * */
/* *************************************************************************** */

/*
 * Maximum number of descriptors we accept when inspecting
 * a GDT. This prevents an unreasonable GDTR limit from
 * causing an excessively large memory traversal.
 */
#define GDT_DEBUG_MAX_ENTRIES   64

/* Color palette of the dump. */
#define COLOR_TITLE             VGA_COLOR_YELLOW
#define COLOR_SECTION           VGA_COLOR_LIGHT_CYAN
#define COLOR_LABEL             VGA_COLOR_DARK_GREY
#define COLOR_VALUE             VGA_COLOR_WHITE
#define COLOR_TEXT              VGA_COLOR_LIGHT_GREY
#define COLOR_BIT_ON            VGA_COLOR_LIGHT_GREEN
#define COLOR_BIT_OFF           VGA_COLOR_DARK_GREY
#define COLOR_CODE              VGA_COLOR_LIGHT_MAGENTA
#define COLOR_DATA              VGA_COLOR_LIGHT_BLUE
#define COLOR_NULL              VGA_COLOR_DARK_GREY
#define COLOR_SYSTEM            VGA_COLOR_BROWN
#define COLOR_SEGREG            VGA_COLOR_YELLOW
#define COLOR_WARNING           VGA_COLOR_YELLOW
#define COLOR_ERROR             VGA_COLOR_LIGHT_RED

/* *************************************************************************** */
/* *                                  MODELS                                 * */
/* *************************************************************************** */

/* The selector held by each segment register. */
struct segregs_s {
    uint16_t    cs;
    uint16_t    ds;
    uint16_t    es;
    uint16_t    fs;
    uint16_t    gs;
    uint16_t    ss;
};

/* *************************************************************************** */
/* *                            INTERNAL FUNCTIONS                           * */
/* *************************************************************************** */

/* * ============================== PRINTING =============================== * */

/* Print `value` in hexadecimal on exactly `digits` digits (printk has no width). */
static void put_hex(uint32_t value, unsigned int digits)
{
    static const char   hex[] = "0123456789ABCDEF";

    while (digits-- > 0)
        printk("%c", hex[(value >> (digits * 4)) & 0xF]);
}

/* Print a dimmed label, then a bright hexadecimal value. */
static void put_field_hex(const char *label, uint32_t value, unsigned int digits)
{
    tty_set_fg(COLOR_LABEL);
    printk("%s", label);
    tty_set_fg(COLOR_VALUE);
    printk("0x");
    put_hex(value, digits);
}

/* Print a one-bit flag: green when set, grey when clear. */
static void put_bit(const char *name, unsigned int bit)
{
    tty_set_fg(bit ? COLOR_BIT_ON : COLOR_BIT_OFF);
    printk("%s=%u ", name, bit);
}

/* Print a section header. */
static void put_section(const char *title)
{
    tty_set_fg(COLOR_SECTION);
    printk("\n[ %s ]\n", title);
}

/* Print a warning or error line. */
static void put_alert(enum vga_color color, const char *prefix, const char *msg)
{
    tty_set_fg(color);
    printk("  %s: %s\n", prefix, msg);
}

/* * ============================ SEGMENT REGS ============================= * */

/* Read all current segment selectors. */
static void read_segregs(struct segregs_s *regs)
{
    __asm__ volatile ("mov %%cs, %0" : "=r"(regs->cs));
    __asm__ volatile ("mov %%ds, %0" : "=r"(regs->ds));
    __asm__ volatile ("mov %%es, %0" : "=r"(regs->es));
    __asm__ volatile ("mov %%fs, %0" : "=r"(regs->fs));
    __asm__ volatile ("mov %%gs, %0" : "=r"(regs->gs));
    __asm__ volatile ("mov %%ss, %0" : "=r"(regs->ss));
}

/*
 * Display a segment selector.
 *
 * Selector layout:
 * - Index: bits 3 to 15
 * - TI:    bit 2
 * - RPL:   bits 0 to 1
 */
static void print_selector(const char *name, uint16_t selector)
{
    tty_set_fg(COLOR_SEGREG);
    printk("  %s ", name);
    tty_set_fg(COLOR_VALUE);
    printk("0x");
    put_hex(selector, 4);
    tty_set_fg(COLOR_LABEL);
    printk("  index ");
    tty_set_fg(COLOR_VALUE);
    printk("%u", (unsigned int)(selector >> 3));
    tty_set_fg(COLOR_LABEL);
    printk("  TI ");
    tty_set_fg(COLOR_VALUE);
    printk("%s", (selector >> 2) & 0x1 ? "LDT" : "GDT");
    tty_set_fg(COLOR_LABEL);
    printk("  RPL ");
    tty_set_fg(COLOR_VALUE);
    printk("%u\n", (unsigned int)(selector & 0x3));
}

/* Print the names of the segment registers that select GDT entry `index`. */
static void print_users(const struct segregs_s *regs, uint32_t index)
{
    const struct { const char *name; uint16_t sel; } list[] = {
        { "CS", regs->cs }, { "DS", regs->ds }, { "ES", regs->es },
        { "FS", regs->fs }, { "GS", regs->gs }, { "SS", regs->ss },
    };
    int printed = 0;

    tty_set_fg(COLOR_SEGREG);
    for (size_t i = 0; i < sizeof(list) / sizeof(list[0]); i++) {
        if ((list[i].sel >> 3) != index || ((list[i].sel >> 2) & 0x1))
            continue;
        printk("%s%s", printed ? " " : "  <- ", list[i].name);
        printed = 1;
    }
}

/* * ============================= DESCRIPTORS ============================= * */

/* Print the kind of a descriptor (NULL, CODE, DATA, SYSTEM) in its color. */
static void print_kind(const struct seg_desc_s *desc)
{
    const uint8_t   access = desc->attributes;
    const uint8_t   *bytes = (const uint8_t *)desc;
    int             is_null = 1;

    for (size_t i = 0; i < sizeof(*desc); i++)
        if (bytes[i] != 0)
            is_null = 0;

    if (is_null) {
        tty_set_fg(COLOR_NULL);
        printk("NULL");
    } else if (!(access & SEG_ATTR_S)) {
        tty_set_fg(COLOR_SYSTEM);
        printk("SYSTEM");
    } else if (access & SEG_ATTR_E) {
        tty_set_fg(COLOR_CODE);
        printk("CODE  ring %u", (unsigned int)((access >> 5) & 3));
    } else {
        tty_set_fg(COLOR_DATA);
        printk("DATA  ring %u", (unsigned int)((access >> 5) & 3));
    }
}

/* Display one GDT descriptor. */
static void print_descriptor(const struct seg_desc_s *desc, uint32_t index,
    const struct segregs_s *regs)
{
    const uint32_t  base = SEG_DESC_GET_BASE(desc);
    const uint32_t  raw_limit = SEG_DESC_GET_LIMIT(desc);
    const uint8_t   access = desc->attributes;
    const uint8_t   flags = desc->flags;
    const uint8_t   *bytes = (const uint8_t *)desc;
    const unsigned  g = (flags >> 3) & 1;

    /* With G=1, the limit counts 4 KiB pages: (raw_limit << 12) | 0xFFF. */
    const uint32_t  effective_limit = g ? (raw_limit << 12) | 0xFFF : raw_limit;

    /* Header: index, address, kind, and the segment registers using it. */
    tty_set_fg(COLOR_TITLE);
    printk("\n #%u ", (unsigned int)index);
    tty_set_fg(COLOR_LABEL);
    printk("@0x");
    put_hex((uint32_t)(uintptr_t)desc, 8);
    printk("  ");
    print_kind(desc);
    print_users(regs, index);
    printk("\n");

    /* Base and limit. */
    put_field_hex("    base   ", base, 8);
    put_field_hex("   limit ", raw_limit, 5);
    tty_set_fg(COLOR_LABEL);
    printk(" -> ");
    tty_set_fg(COLOR_VALUE);
    printk("0x");
    put_hex(effective_limit, 8);
    tty_set_fg(COLOR_LABEL);
    printk(g ? " (4 KiB pages)\n" : " (bytes)\n");

    /* Access byte. */
    put_field_hex("    access ", access, 2);
    printk("   ");
    put_bit("P", (access >> 7) & 1);
    tty_set_fg(COLOR_VALUE);
    printk("DPL=%u ", (unsigned int)((access >> 5) & 3));
    put_bit("S", (access >> 4) & 1);
    put_bit("E", (access >> 3) & 1);
    put_bit("DC", (access >> 2) & 1);
    put_bit("RW", (access >> 1) & 1);
    put_bit("A", access & 1);
    printk("\n");

    /* Flags nibble. */
    put_field_hex("    flags  ", flags, 1);
    printk("    ");
    put_bit("G", g);
    put_bit("DB", (flags >> 2) & 1);
    put_bit("L", (flags >> 1) & 1);
    put_bit("AVL", flags & 1);
    printk("\n");

    /* Raw bytes, as stored in memory. */
    tty_set_fg(COLOR_LABEL);
    printk("    bytes  ");
    tty_set_fg(COLOR_TEXT);
    for (size_t i = 0; i < sizeof(*desc); i++) {
        put_hex(bytes[i], 2);
        printk(" ");
    }
    printk("\n");
}

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/*
 * Display the complete current GDT state.
 *
 * This function must be called:
 * - Before LGDT to inspect GRUB's GDT.
 * - After LGDT and segment-register reload to inspect our GDT.
 */
void gdt_debug_dump(const char *label)
{
    struct gdtr_s       gdtr;
    struct segregs_s    regs;
    uint32_t            count;

    __asm__ volatile ("sgdt %0" : "=m"(gdtr) : : "memory");
    read_segregs(&regs);
    count = ((uint32_t)gdtr.limit + 1) / sizeof(struct seg_desc_s);

    /* Title. */
    tty_set_fg(COLOR_TITLE);
    printk("================================================================================");
    printk(" GDT DEBUG: %s\n", label);
    printk("================================================================================");

    /* GDTR. */
    put_section("GDTR");
    put_field_hex("  base ", gdtr.base, 8);
    put_field_hex("   limit ", gdtr.limit, 4);
    tty_set_fg(COLOR_LABEL);
    printk("   size ");
    tty_set_fg(COLOR_VALUE);
    printk("%u", (unsigned int)((uint32_t)gdtr.limit + 1));
    tty_set_fg(COLOR_LABEL);
    printk(" bytes   entries ");
    tty_set_fg(COLOR_VALUE);
    printk("%u\n", (unsigned int)count);

    /* Segment registers. */
    put_section("SEGMENT REGISTERS");
    print_selector("CS", regs.cs);
    print_selector("DS", regs.ds);
    print_selector("ES", regs.es);
    print_selector("FS", regs.fs);
    print_selector("GS", regs.gs);
    print_selector("SS", regs.ss);

    /* Descriptors, after basic sanity checks before dereferencing GDTR.base. */
    put_section("DESCRIPTORS");
    if ((gdtr.limit + 1) % sizeof(struct seg_desc_s) != 0)
        put_alert(COLOR_WARNING, "WARNING", "GDT size is not a multiple of 8");
    if (gdtr.base == 0)
        put_alert(COLOR_ERROR, "ERROR", "GDT base is NULL");
    else if (count == 0)
        put_alert(COLOR_ERROR, "ERROR", "Empty GDT");
    else if (count > GDT_DEBUG_MAX_ENTRIES)
        put_alert(COLOR_ERROR, "ERROR", "Too many descriptors to inspect");
    else {
        const struct seg_desc_s *entries = (const struct seg_desc_s *)gdtr.base;

        for (uint32_t i = 0; i < count; i++)
            print_descriptor(&entries[i], i, &regs);
    }

    tty_set_fg(COLOR_TEXT);
}
