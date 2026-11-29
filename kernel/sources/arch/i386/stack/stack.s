# Role:
#   Our Kernel's stack:
#   - Reserves the memory esp points to from kernel_init onward (sources/arch/i386/lifecycle/boot.s).
#   - Exports its bounds to the rest of the kernel (includes/arch/i386/stack.h).
#
# Documentation:
#   - https://wiki.osdev.org/Bare_Bones
#   - https://www.gnu.org/software/grub/manual/multiboot/multiboot.html#Machine-state

###############################################################################
# #                              CONFIGURATION                              # #
###############################################################################

.intel_syntax noprefix                                              # Use Intel syntax.
.code32                                                             # Encode instructions for 32-bit protected mode.

###############################################################################
# #                                CONSTANTS                                # #
###############################################################################

.set STACK_ALIGN,                   16                              # 16 bytes. esp must be 16-byte aligned at each call (i386 System V ABI, as used by GCC).
.set STACK_SIZE,                    16 * 1024                       # 16 KiB. Same as osdev's Bare Bones: enough while the kernel has no deep recursion.

###############################################################################
# #                                 SECTIONS                                # #
###############################################################################

# Uninitialized read-write data (zeroed at startup).
.section .bss

    .balign STACK_ALIGN                                             # Align the stack on STACK_ALIGN bytes.
    .global stack_bottom
stack_bottom:                                                       # Lowest address of the stack: esp must never go below it (overflow).
    .skip STACK_SIZE                                                # Reserve STACK_SIZE uninitialized bytes for the kernel's stack.
    .global stack_top
stack_top:                                                          # Highest address of the stack. esp starts here.
