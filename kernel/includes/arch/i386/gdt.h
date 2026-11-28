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
# include <stdint.h>

/* *************************************************************************** */
/* *                              PROJECT MACROS                             * */
/* *************************************************************************** */

# define SEG_DESC_BASE(base)                \
    .base0  = (base) & 0xFFFF,              \
    .base1  = ((base) >> 16) & 0xFF,        \
    .base2  = ((base) >> 24) & 0xFF

# define SEG_DESC_LIMIT(limit)              \
    .limit0 = (limit) & 0xFFFF,             \
    .limit1 = ((limit) >> 16) & 0xF

/* *************************************************************************** */
/* *                                  MODELS                                 * */
/* *************************************************************************** */

/* * ================================ ENUMS ================================ * */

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

/* *************************************************************************** */
/* *                        GLOBAL VARIABLES (EXTERN)                        * */
/* *************************************************************************** */

/** @brief The Global Descriptor Table. Its address (0x800) is defined in kernel.ld. */
extern struct seg_desc_s    gdt[];

/* *************************************************************************** */
/* *                                PROTOTYPES                               * */
/* *************************************************************************** */

#endif /* ARCH_I386_GDT_H */
