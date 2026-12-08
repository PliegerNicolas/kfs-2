# Role:
#   Our Kernel's entry-point:
#   - The bridge between a Multiboot (V1) bootloader and our kernel binary.
#   - The kernel's bootstrap code.
#
# Objective/Requirements:
#   - Must specify the CPU's final state instead of returning (interrupts disabled, halted...).
#   - Must check the boot protocol: the bootloader's magic number (header emitted by multiboot.s).
#   - Must load our own GDT before any C code relies on segments (the bootloader's GDTR may be invalid).
#   - Must provide whatever the ABI of the compiler used for the kernel's non-ASM code expects.
#   - Must export the entry symbol expected by the linker script (file: ../linker/kernel.ld).
#
# Documentation:
#   - https://wiki.osdev.org/Bare_Bones
#   - https://wiki.osdev.org/Multiboot_1_Higher_Half_x86_Bare_Bones
#   - https://www.gnu.org/software/grub/manual/multiboot/multiboot.html#Machine-state

###############################################################################
# #                              CONFIGURATION                              # #
###############################################################################

.intel_syntax noprefix                                              # Use Intel syntax.
.code32                                                             # Encode instructions for 32-bit protected mode.

###############################################################################
# #                                 INCLUDES                                # #
###############################################################################

.include "arch/i386/asm.inc"
.include "arch/i386/multiboot.inc"

###############################################################################
# #                                 IMPORTS                                 # #
###############################################################################

.extern kernel_main                                                 # C entry point (sources/main.c).
.extern kernel_halt                                                 # Final CPU state, never returns (sources/arch/i386/lifecycle/halt.c).
.extern stack_top                                                   # Highest address of the kernel's stack (sources/arch/i386/stack/stack.s).
.extern cr0_init                                                    # CR0 assertions and setup (sources/arch/i386/control_registers/cr0.c).
.extern gdt_init                                                    # GDT setup and segment registers reload (sources/arch/i386/gdt/gdt.c).

###############################################################################
# #                                 SECTIONS                                # #
###############################################################################

# The program's actual executable code.
.section .text

    .balign BASE_ALIGN                                              # Align function entry.
    .global kernel_init                                             # Export the symbol (entry point expected by the linker script).
kernel_init:                                                        # void kernel_init(void) __attribute__((noreturn))
    cli                                                             # Disable interrupts. Multiboot guarantees it, forced anyway.
    cld                                                             # Clear Direction Flag: the ABI requires it on function entry, Multiboot leaves it undefined.
    mov esp, offset stack_top                                       # Point esp to the top of our stack.
    xor ebp, ebp                                                    # Set ebp to 0 to indicate no previous stack-frame.
    ASSERT_MULTIBOOT_V1 kernel_halt                                 # eax still holds the bootloader's magic (untouched above).
    sub esp, 8                                                      # Padding: keeps esp 16-byte aligned once eax and ebx are pushed.
    push ebx                                                        # Save the Multiboot info address before any call (kernel_main's 2nd argument).
    push eax                                                        # Save the Multiboot magic before any call (kernel_main's 1st argument).
    call cr0_init                                                   # Assert and set CR0 (protected mode must be on before loading our GDT).
    call gdt_init                                                   # Load our GDT: every segment is ours from here on.
    call kernel_main                                                # Hand control over to the C kernel.
    call kernel_halt                                                # If kernel_main ever returns, halt the CPU for good.
DECLARE_AS_FUNCTION kernel_init

# Read-only data (constants, string literals).
.section .rodata

# Initialized read-write data.
.section .data

# Uninitialized read-write data (zeroed at startup).
.section .bss
