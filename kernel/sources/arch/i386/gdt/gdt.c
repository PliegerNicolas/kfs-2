/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
# include "arch/i386/gdt.h"
# include "lib.h"

/* Freestanding headers */

/* *************************************************************************** */
/* *                             GLOBAL VARIABLES                            * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

/**
 * @note Protected Mode + Flat Model: The base is systematically 0x0.
 * GRUB's multiboot uses a Protected Mode + Flat Model also.
 * 
 * @note https://wiki.osdev.org/GDT_Tutorial
*/
static const struct seg_desc_s  gdt_template[GDT_INDEX_COUNT] = {
    [GDT_INDEX_NULL] = {
        SEG_DESC_BASE(0x00000000),
        SEG_DESC_LIMIT(0x00000),
        .attributes = 0,
        .flags      = 0,
    },
    [GDT_INDEX_KERNEL_CODE] = {
        SEG_DESC_BASE(0x00000000),
        SEG_DESC_LIMIT(0xFFFFF),
        .attributes = SEG_ATTR_P | SEG_ATTR_DPL0 | SEG_ATTR_S | SEG_ATTR_E | SEG_ATTR_RW,
        .flags      = SEG_FLAG_G | SEG_FLAG_DB,
    },
    [GDT_INDEX_KERNEL_DATA] = {
        SEG_DESC_BASE(0x00000000),
        SEG_DESC_LIMIT(0xFFFFF),
        .attributes = SEG_ATTR_P | SEG_ATTR_DPL0 | SEG_ATTR_S | SEG_ATTR_RW,
        .flags      = SEG_FLAG_G | SEG_FLAG_DB,
    },
    [GDT_INDEX_KERNEL_STACK] = {
        SEG_DESC_BASE(0x00000000),
        SEG_DESC_LIMIT(0xFFFFF),
        .attributes = SEG_ATTR_P | SEG_ATTR_DPL0 | SEG_ATTR_S | SEG_ATTR_RW,
        .flags      = SEG_FLAG_G | SEG_FLAG_DB,
    },
    [GDT_INDEX_USER_CODE] = {
        SEG_DESC_BASE(0x00000000),
        SEG_DESC_LIMIT(0xFFFFF),
        .attributes = SEG_ATTR_P | SEG_ATTR_DPL3 | SEG_ATTR_S | SEG_ATTR_E | SEG_ATTR_RW,
        .flags      = SEG_FLAG_G | SEG_FLAG_DB,
    },
    [GDT_INDEX_USER_DATA] = {
        SEG_DESC_BASE(0x00000000),
        SEG_DESC_LIMIT(0xFFFFF),
        .attributes = SEG_ATTR_P | SEG_ATTR_DPL3 | SEG_ATTR_S | SEG_ATTR_RW,
        .flags      = SEG_FLAG_G | SEG_FLAG_DB,
    },
    [GDT_INDEX_USER_STACK] = {
        SEG_DESC_BASE(0x00000000),
        SEG_DESC_LIMIT(0xFFFFF),
        .attributes = SEG_ATTR_P | SEG_ATTR_DPL3 | SEG_ATTR_S | SEG_ATTR_RW,
        .flags      = SEG_FLAG_G | SEG_FLAG_DB,
    },
};

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

static inline void  clear_interrupt_flag(void)
{
    __asm__ volatile ("cli");
}

/* * =============================== EXTERN ================================ * */

// TODO: secure, explain or justify why nothing breaks when we change the GDT.
// It matches GRUB's GDT behaviour so it magically matches but it is stated and ensured nowhere.
// We cannot just skim over this concept.

void    gdt_init(void)
{
    struct gdtr_s   gdtr;

    clear_interrupt_flag();
    memcpy(gdt, gdt_template, sizeof(gdt_template));
    gdtr.base = (uint32_t)gdt;
    gdtr.limit = sizeof(gdt_template) - 1;
    gdtr_write(&gdtr);
    gdtsr_write();
}

struct gdt_view_s   gdt_view(void)
{
    struct gdtr_s   gdtr;

    gdtr_read(&gdtr);
    return (struct gdt_view_s){
        .entries = (const struct seg_desc_s *)gdtr.base,
        .count = (gdtr.limit + 1) / sizeof(struct seg_desc_s),
    };
}
