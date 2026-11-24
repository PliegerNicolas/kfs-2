# Role:
#   Our Kernel's exit-point:
#     - Puts the CPU in its final state once the kernel has nothing left to do.
#     - Must be callable from the boot code and from C.
#     - Must never return. Only dictate a predictable final state for the CPU.
#
# Documentation:
#   - https://wiki.osdev.org/Bare_Bones

###############################################################################
# #                              CONFIGURATION                              # #
###############################################################################

.intel_syntax noprefix                                      # Use Intel syntax.
.code32                                                     # Encode instru ctions for 32-bit protected mode.

###############################################################################
# #                                 INCLUDES                                # #
###############################################################################

.include "arch/i386/asm.inc"

###############################################################################
# #                                 IMPORTS                                 # #
###############################################################################

###############################################################################
# #                                CONSTANTS                                # #
###############################################################################

###############################################################################
# #                                  MACROS                                 # #
###############################################################################

###############################################################################
# #                                 SECTIONS                                # #
###############################################################################

# The program's actual executable code.
.section .text

    .balign BASE_ALIGN                                      # Align function entry on an instruction fetch block.
    .global kernel_halt                                     # Export the symbol (called from boot.s and C).
kernel_halt:                                                # void kernel_halt(void) __attribute__ ((noreturn))
    cli                                                     # Disable maskable interrupts so nothing wakes the CPU.
.Lloop:
    hlt                                                     # Halt the CPU until the next interrupt.
    jmp .Lloop                                              # Jumps to .Lloop if woken, so we never return.
DECLARE_AS_FUNCTION kernel_halt

# Read-only data (constants, string literals).
.section .rodata

# Initialized read-write data.
.section .data

# Uninitialized read-write data (zeroed at startup).
.section .bss
