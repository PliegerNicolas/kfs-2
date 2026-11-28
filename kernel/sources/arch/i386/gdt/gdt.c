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

/** @note https://wiki.osdev.org/GDT_Tutorial */
static const struct seg_desc_s  gdt_template[] = {
    /* 0. Null descriptor */
    {
        SEG_DESC_BASE(0x00000000),
        SEG_DESC_LIMIT(0x00000),
        .attributes = 0,
        .flags      = 0,
    },
    /* 1. Kernel Mode Code Segment */
    {
        SEG_DESC_BASE(0x00000000),
        SEG_DESC_LIMIT(0xFFFFF),
        .attributes = SEG_ATTR_P | SEG_ATTR_DPL0 | SEG_ATTR_S | SEG_ATTR_E | SEG_ATTR_RW,
        .flags      = SEG_FLAG_G | SEG_FLAG_DB,
    },
    /* 2. Kernel Mode Data Segment */
    {
        SEG_DESC_BASE(0x00000000),
        SEG_DESC_LIMIT(0xFFFFF),
        .attributes = SEG_ATTR_P | SEG_ATTR_DPL0 | SEG_ATTR_S | SEG_ATTR_RW,
        .flags      = SEG_FLAG_G | SEG_FLAG_DB,
    },
    /* 3. Kernel Mode Stack Segment */
    {
        SEG_DESC_BASE(0x00000000),
        SEG_DESC_LIMIT(0xFFFFF),
        .attributes = SEG_ATTR_P | SEG_ATTR_DPL0 | SEG_ATTR_S | SEG_ATTR_RW,
        .flags      = SEG_FLAG_G | SEG_FLAG_DB,
    },
    /* 4. User Mode Code Segment */
    {
        SEG_DESC_BASE(0x00000000),
        SEG_DESC_LIMIT(0xFFFFF),
        .attributes = SEG_ATTR_P | SEG_ATTR_DPL3 | SEG_ATTR_S | SEG_ATTR_E | SEG_ATTR_RW,
        .flags      = SEG_FLAG_G | SEG_FLAG_DB,
    },
    /* 5. User Mode Data Segment */
    {
        SEG_DESC_BASE(0x00000000),
        SEG_DESC_LIMIT(0xFFFFF),
        .attributes = SEG_ATTR_P | SEG_ATTR_DPL3 | SEG_ATTR_S | SEG_ATTR_RW,
        .flags      = SEG_FLAG_G | SEG_FLAG_DB,
    },
    /* 6. User Mode Stack Segment */
    {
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

static inline void  gdt_load(const struct gdtr_s *gdtr)
{
    __asm__ volatile ("lgdt %0" : : "m"(*gdtr) : "memory");
}

/* * =============================== EXTERN ================================ * */

void    gdt_init(void)
{
    struct gdtr_s   gdtr;

    memcpy(gdt, gdt_template, sizeof(gdt_template));

    gdtr.base = (uint32_t)gdt;
    gdtr.limit = sizeof(gdt_template) - 1;

    gdt_load(&gdtr);
}
