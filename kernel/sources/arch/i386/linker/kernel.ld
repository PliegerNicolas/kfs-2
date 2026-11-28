/*
 * Intent:
 * This GNU linker (ld) script is intended for i386 systems.
 *
 * Documentation:
 * - https://sourceware.org/binutils/docs/ld/Scripts.html
 * - https://wiki.osdev.org/Bare_Bones
 * - https://wiki.osdev.org/Linker_Scripts
 * - https://wiki.osdev.org/Memory_Map_(x86)
 *
 * Good To Know:
 * - Our kernel does not provide paging -yet-: it must run at the physical address it is linked at.
 * - The first MiB of memory is the CPU's real-mode address space (cf. https://wiki.osdev.org/Real_Mode).
 *   Firmware and hardware use parts of it, and firmware may reserve additional space.
 *   Our kernel must never overwrite them.
*/

/* *************************************************************************** */
/* *                              CONFIGURATION                              * */
/* *************************************************************************** */

OUTPUT_ARCH(i386)
ENTRY(kernel_init)

/* *************************************************************************** */
/* *                             ABSOLUTE SYMBOLS                            * */
/* *************************************************************************** */

/* * ======================= BIOS & HARDWARE RESERVED ====================== * */

/* Set up by the BIOS during POST, or wired to these addresses by the hardware. Never touch. */

/* Real-mode Interrupt Vector Table (BIOS): 256 far pointers. Unused in protected mode. */
PROVIDE(_bios_ivt_start         = 0x00000);
PROVIDE(_bios_ivt_end           = 0x00400);

/* BIOS Data Area (BIOS): hardware info (COM/LPT ports, EBDA location, ...). */
PROVIDE(_bios_bda_start         = 0x00400);
PROVIDE(_bios_bda_end           = 0x00500);

/* Extended BIOS Data Area (BIOS): variable size, its real start is stored in the BDA at 0x40E. */
PROVIDE(_bios_ebda_start        = 0x80000);
PROVIDE(_bios_ebda_end          = 0xA0000);

/* Video memory (hardware): VGA graphics at 0xA0000, monochrome text at 0xB0000, color text at 0xB8000. */
PROVIDE(_video_memory_start     = 0xA0000);
PROVIDE(_video_memory_end       = 0xC0000);

/* Video BIOS (ROM). */
PROVIDE(_video_bios_start       = 0xC0000);
PROVIDE(_video_bios_end         = 0xC8000);

/* BIOS expansions (ROM and hardware): option ROMs of other devices. */
PROVIDE(_bios_expansions_start  = 0xC8000);
PROVIDE(_bios_expansions_end    = 0xF0000);

/* Motherboard BIOS (ROM). */
PROVIDE(_bios_rom_start         = 0xF0000);
PROVIDE(_bios_rom_end           = 0x100000);

/* * =========================== GRUB RECLAIMABLE ========================== * */

/* Used while booting only: free once GRUB has handed over control. */

/* Boot sector: where the BIOS loads GRUB's first stage. */
PROVIDE(_boot_sector_start      = 0x07C00);
PROVIDE(_boot_sector_end        = 0x07E00);

/* * ============================ KERNEL USABLE ============================ * */

/* Free conventional memory, and what the kernel places there. */

/* Conventional memory: guaranteed free. */
PROVIDE(_low_free0_start        = 0x00500);
PROVIDE(_low_free0_end          = 0x07C00);

/* Global Descriptor Table: placed in the first free conventional memory region. */
gdt = 0x800;

/* Conventional memory: free, as long as GRUB's multiboot info is not stored here. */
PROVIDE(_low_free1_start        = 0x07E00);
PROVIDE(_low_free1_end          = 0x80000);

/* *************************************************************************** */
/* *                                 SECTIONS                                * */
/* *************************************************************************** */

/* Matches object file sections (.text, .data, ...) by name, groups them and maps each group to an address in memory. */
SECTIONS
{
    /* Start address: the sections below are placed one after another from here. */
    HIDDEN(KERNEL_PHYSICAL_START_ADDR = 1M);
    . = KERNEL_PHYSICAL_START_ADDR;

    PROVIDE(_image_start = .);

    /* The program's code. The multiboot header comes first so the bootloader finds it early in the file. */
    .text ALIGN(CONSTANT(MAXPAGESIZE)) : {
        PROVIDE(_text_start = .);
        KEEP(*(.multiboot))
        *(.text .text.*)
        PROVIDE(_text_end = .);
    }

    /* Read-only data (constants, string literals). */
    .rodata ALIGN(CONSTANT(MAXPAGESIZE)) : {
        PROVIDE(_rodata_start = .);
        *(.rodata .rodata.*)
        PROVIDE(_rodata_end = .);
    }

    /* Initialized read-write data. */
    .data ALIGN(CONSTANT(MAXPAGESIZE)) : {
        PROVIDE(_data_start = .);
        *(.data .data.*)
        PROVIDE(_data_end = .);
    }

    /* Uninitialized read-write data (zeroed at startup). */
    .bss ALIGN(CONSTANT(MAXPAGESIZE)) : {
        PROVIDE(_bss_start = .);
        *(COMMON)
        *(.bss .bss.*)
        PROVIDE(_bss_end = .);
    }

    PROVIDE(_image_end = .);
}
