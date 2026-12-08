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
 * - Our kernel does not provide paging -yet-: it must run at the physical address it is linked at (enforced by ASSERTIONS).
 * - The first MiB of memory is the CPU's real-mode address space (cf. https://wiki.osdev.org/Real_Mode).
 *   Firmware and hardware use parts of it, and firmware may reserve additional space.
 *   Our kernel must never overwrite them.
 * - MultibootV1 only guarantees where the kernel's image is loaded.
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

/* * ============================ KERNEL USABLE ============================ * */

/* Free conventional memory, and what the kernel places there. */

/*
 * Conventional memory: usable once the bootloader has handed over control.
 * It may contain the bootloader's boot sector and data (multiboot info, memory map, ...): unused by our kernel, so overwritable.
*/
PROVIDE(_low_free_start         = 0x00500);
PROVIDE(_low_free_end           = 0x80000);

/* Fixed address for our Global Descriptor Table. */
gdt = 0x800;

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

    /* Never loaded: compiler metadata and unwind tables the kernel does not use. */
    /DISCARD/ : {
        *(.comment)
        *(.note .note.*)
        *(.eh_frame .eh_frame_hdr)
    }
}

/* *************************************************************************** */
/* *                                ASSERTIONS                               * */
/* *************************************************************************** */

/* No paging: every section must be loaded at the address it is linked at (VMA == LMA). */
ASSERT(ADDR(.text)   == LOADADDR(.text),   ".text must be loaded at the address it is linked at (no paging).")
ASSERT(ADDR(.rodata) == LOADADDR(.rodata), ".rodata must be loaded at the address it is linked at (no paging).")
ASSERT(ADDR(.data)   == LOADADDR(.data),   ".data must be loaded at the address it is linked at (no paging).")
ASSERT(ADDR(.bss)    == LOADADDR(.bss),    ".bss must be loaded at the address it is linked at (no paging).")

/* The GDT, at its maximum size (64 KiB), must lie in free conventional memory. */
ASSERT(gdt >= _low_free_start && gdt + 0x10000 <= _low_free_end, "gdt must lie in free conventional memory (outside BIOS reserved areas).")
