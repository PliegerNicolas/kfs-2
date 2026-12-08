#ifndef ARCH_I386_GDT_H
# define ARCH_I386_GDT_H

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
# include <stddef.h>
# include <stdint.h>

/* *************************************************************************** */
/* *                              PROJECT MACROS                             * */
/* *************************************************************************** */

/* GDT: flat contract */

# define GDT_FLAT_BASE (0x00000000)
# define GDT_FLAT_LIMIT (0xFFFFF)

/* GDT SEGMENT: parsing macros */
# define SEG_DESC_BASE(base)                \
    .base0  = (base) & 0xFFFF,              \
    .base1  = ((base) >> 16) & 0xFF,        \
    .base2  = ((base) >> 24) & 0xFF

# define SEG_DESC_LIMIT(limit)              \
    .limit0 = (limit) & 0xFFFF,             \
    .limit1 = ((limit) >> 16) & 0xF

# define SEG_DESC_GET_BASE(seg_desc)        \
    ((uint32_t)(seg_desc)->base0            \
    | ((uint32_t)(seg_desc)->base1 << 16)   \
    | ((uint32_t)(seg_desc)->base2 << 24))

# define SEG_DESC_GET_LIMIT(seg_desc)       \
    ((uint32_t)(seg_desc)->limit0           \
    | ((uint32_t)(seg_desc)->limit1 << 16))

/* *************************************************************************** */
/* *                                  MODELS                                 * */
/* *************************************************************************** */

/* * ================================ ENUMS ================================ * */

/** @brief Ordered index of the GDT table. @note Used as source of truth. */
enum gdt_index_e {
    GDT_INDEX_NULL,
    GDT_INDEX_KERNEL_CODE,
    GDT_INDEX_KERNEL_DATA,
    GDT_INDEX_KERNEL_STACK,
    GDT_INDEX_USER_CODE,
    GDT_INDEX_USER_DATA,
    GDT_INDEX_USER_STACK,

    GDT_INDEX_COUNT,
};



/** @brief Bits of the Segment Descriptor's attributes byte (OSDev's "access byte"). */
enum seg_desc_attr_e {
    SEG_ATTR_A      = 1u << 0,  /* Accessed: set by the CPU. Marks the segment as loaded at least once since cleared. */
    SEG_ATTR_RW     = 1u << 1,  /* Read/Write: marks code segments as readable and data segments as writable. */
    SEG_ATTR_DC     = 1u << 2,  /* Direction/Conforming: marks data segments as growing downwards and code segments as callable from lower privilege. */
    SEG_ATTR_E      = 1u << 3,  /* Executable: marks as a code segment instead of a data segment. */
    SEG_ATTR_S      = 1u << 4,  /* Descriptor type: marks as a code/data segment instead of a system segment (TSS, LDT). */
    SEG_ATTR_DPL0   = 0u << 5,  /* Descriptor Privilege Level 0: marks as kernel-only. */
    SEG_ATTR_DPL1   = 1u << 5,  /* Descriptor Privilege Level 1: marks as ring 1. Unused by most kernels. */
    SEG_ATTR_DPL2   = 2u << 5,  /* Descriptor Privilege Level 2: marks as ring 2. Unused by most kernels. */
    SEG_ATTR_DPL3   = 3u << 5,  /* Descriptor Privilege Level 3: marks as accessible from user mode. */
    SEG_ATTR_P      = 1u << 7,  /* Present: marks as valid. Loading it otherwise raises an exception. */
};
/** @brief Bits of the Segment Descriptor's flags nibble. */
enum seg_desc_flag_e {
    SEG_FLAG_AVL    = 1u << 0,  /* Available: flag ignored by the CPU. Free for the kernel to use and interpret. */
    SEG_FLAG_L      = 1u << 1,  /* Long mode: marks as a 64-bit code segment (only considered in long mode). */
    SEG_FLAG_DB     = 1u << 2,  /* Default/Big: marks as a 32-bit segment instead of a 16-bit one. Raises an exception if set along with L in long mode. */
    SEG_FLAG_G      = 1u << 3,  /* Granularity: marks the limit unit as 4 KiB pages instead of bytes. */

    SEG_FLAG_FLAT   = SEG_FLAG_G | SEG_FLAG_DB, /* Default for the GDT flat model. */
};

/** @brief Segment Selector's Table Indicator (bit 2). */
enum seg_sel_ti_e {
    SEG_SEL_TI_GDT  = 0,    /* Table Indicator: selects a descriptor from the GDT. */
    SEG_SEL_TI_LDT  = 1,    /* Table Indicator: selects a descriptor from the LDT. */
};
/** @brief Segment Selector's Requested Privilege Level (bits 0-1). */
enum seg_sel_rpl_e {
    SEG_SEL_RPL0    = 0,    /* Requested Privilege Level 0: kernel. */
    SEG_SEL_RPL1    = 1,    /* Requested Privilege Level 1: unused by most kernels. */
    SEG_SEL_RPL2    = 2,    /* Requested Privilege Level 2: unused by most kernels. */
    SEG_SEL_RPL3    = 3,    /* Requested Privilege Level 3: user. */
};

/* * ========================== STRUCTS & UNIONS =========================== * */


/** @brief The value held by the Global Descriptor Table Register. */
struct gdtr_s {
    uint16_t    limit;          /* Limit: marks the end of the table, as its size in bytes minus 1. */
    uint32_t    base;           /* Base: marks the start of the table, as the linear address of its first entry. */
} __attribute__((packed));      /* Packed: prevents the compiler from adding padding the CPU wouldn't expect. */
_Static_assert(sizeof(struct gdtr_s) == 6, "A GDTR must be 6 bytes.");

/** @brief A Segment Descriptor representing one entry of the GDT or LDT. */
struct seg_desc_s {
    uint16_t    limit0;         /* Limit low: holds bits 0-15 of the segment's limit. */
    uint16_t    base0;          /* Base low: holds bits 0-15 of the segment's base. */
    uint8_t     base1;          /* Base middle: holds bits 16-23 of the segment's base. */
    uint8_t     attributes;     /* Attributes/access byte: holds the seg_desc_attr_e bits (presence, privilege, type, permissions). */
    uint8_t     limit1  :4;     /* Limit high: holds bits 16-19 of the segment's limit. */
    uint8_t     flags   :4;     /* Flags: holds the seg_desc_flag_e bits (granularity, size, long mode). */
    uint8_t     base2;          /* Base high: holds bits 24-31 of the segment's base. */
} __attribute__((packed));      /* Packed: prevents the compiler from adding padding the CPU wouldn't expect. */
_Static_assert(sizeof(struct seg_desc_s) == 8, "A Segment Descriptor must be 8 bytes.");

/** @brief A read-only view of the GDT currently loaded in the GDTR. */
struct gdt_view_s {
    const struct seg_desc_s *const  entries;
    const size_t                    count;
};

/** @brief A read-only, decoded view of one Segment Descriptor. */
struct seg_desc_view_s {
    const uint32_t  base;
    const uint32_t  limit;
    const uint8_t   attributes;
    const uint8_t   flags;
};

/* *************************************************************************** */
/* *                             GLOBAL VARIABLES                            * */
/* *************************************************************************** */

/** @brief Defined in `kernel.ld`. */
extern struct seg_desc_s    gdt[];

/* *************************************************************************** */
/* *                                PROTOTYPES                               * */
/* *************************************************************************** */

/* sources/arch/i386/gdt/gdt.c */
void                    gdt_init(void);
struct gdt_view_s       gdt_view(void);

/* sources/arch/i386/gdt/gdt_register.c */
void                    gdtr_write(const struct gdtr_s *gdtr);
void                    gdtr_read(struct gdtr_s *gdtr);

/* sources/arch/i386/gdt/gdt_segment_descriptor.c */
struct seg_desc_view_s  gdt_seg_desc_view(const struct gdt_view_s *gdtv, size_t index);

/* sources/arch/i386/gdt/gdt_segment_registers.c */
void                    gdtsr_write(void);

/* sources/qa/gdt/gdt_debug.c */
void                    gdt_debug_dump(const char *label);

#endif /* ARCH_I386_GDT_H */
