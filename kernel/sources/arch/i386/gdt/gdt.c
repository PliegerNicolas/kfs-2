/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
# include "arch/i386/gdt.h"
# include "lib.h"

/* Freestanding headers */

/* *************************************************************************** */
/* *                                ASSERTIONS                               * */
/* *************************************************************************** */

_Static_assert(
    GDT_FLAT_BASE == 0,
    "GDT_FLAT_BASE must be 0 to match the Multiboot segments' base."
);

_Static_assert(
    GDT_FLAT_LIMIT == 0xFFFFF,
    "GDT_FLAT_LIMIT must be 0xFFFFF (4 GiB with G=1) to match the Multiboot segments' limit."
);

_Static_assert(
    SEG_FLAG_FLAT & SEG_FLAG_G,
    "SEG_FLAG_FLAT must set G so GDT_FLAT_LIMIT spans 4 GiB, matching the Multiboot segments' limit."
);

_Static_assert(
    SEG_FLAG_FLAT & SEG_FLAG_DB,
    "SEG_FLAG_FLAT must set DB to match the Multiboot segments' 32-bit size."
);

/* *************************************************************************** */
/* *                             GLOBAL VARIABLES                            * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

/**
 * @note Protected Mode + Flat Model: The base is systematically 0x0.
 * Multiboot (V1) hands over a Protected Mode + Flat Model also.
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
        SEG_DESC_BASE(GDT_FLAT_BASE),
        SEG_DESC_LIMIT(GDT_FLAT_LIMIT),
        .attributes = SEG_ATTR_P | SEG_ATTR_DPL0 | SEG_ATTR_S | SEG_ATTR_E | SEG_ATTR_RW,
        .flags      = SEG_FLAG_FLAT,
    },
    [GDT_INDEX_KERNEL_DATA] = {
        SEG_DESC_BASE(GDT_FLAT_BASE),
        SEG_DESC_LIMIT(GDT_FLAT_LIMIT),
        .attributes = SEG_ATTR_P | SEG_ATTR_DPL0 | SEG_ATTR_S | SEG_ATTR_RW,
        .flags      = SEG_FLAG_FLAT,
    },
    [GDT_INDEX_KERNEL_STACK] = {
        SEG_DESC_BASE(GDT_FLAT_BASE),
        SEG_DESC_LIMIT(GDT_FLAT_LIMIT),
        .attributes = SEG_ATTR_P | SEG_ATTR_DPL0 | SEG_ATTR_S | SEG_ATTR_RW,
        .flags      = SEG_FLAG_FLAT,
    },
    [GDT_INDEX_USER_CODE] = {
        SEG_DESC_BASE(GDT_FLAT_BASE),
        SEG_DESC_LIMIT(GDT_FLAT_LIMIT),
        .attributes = SEG_ATTR_P | SEG_ATTR_DPL3 | SEG_ATTR_S | SEG_ATTR_E | SEG_ATTR_RW,
        .flags      = SEG_FLAG_FLAT,
    },
    [GDT_INDEX_USER_DATA] = {
        SEG_DESC_BASE(GDT_FLAT_BASE),
        SEG_DESC_LIMIT(GDT_FLAT_LIMIT),
        .attributes = SEG_ATTR_P | SEG_ATTR_DPL3 | SEG_ATTR_S | SEG_ATTR_RW,
        .flags      = SEG_FLAG_FLAT,
    },
    [GDT_INDEX_USER_STACK] = {
        SEG_DESC_BASE(GDT_FLAT_BASE),
        SEG_DESC_LIMIT(GDT_FLAT_LIMIT),
        .attributes = SEG_ATTR_P | SEG_ATTR_DPL3 | SEG_ATTR_S | SEG_ATTR_RW,
        .flags      = SEG_FLAG_FLAT,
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

/**
 * @brief Loads our flat GDT at 0x800.
 * The GDT switch is transparent since our segments share Multiboot's base (0x0).
*/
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
