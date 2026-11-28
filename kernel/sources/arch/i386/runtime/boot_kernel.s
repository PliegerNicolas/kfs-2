# Role:
#   Our Kernel's entry-point:
#   - The bridge between GRUB and our kernel binary.
#   - The kernel's bootstrap code.
#
# Objective/Requirements:
#   - Must specify the CPU's final state instead of returning (interrupts disabled, halted...).
#   - Must specify the boot protocol: a specific file header (a magic number in the first bytes of the binary. Refer to selected bootloader specs).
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

###############################################################################
# #                                 IMPORTS                                 # #
###############################################################################

.extern kernel_main                                                 # C entry point (sources/main.c).
.extern kernel_halt                                                 # Final CPU state, never returns (sources/arch/i386/runtime/halt_kernel.c).
.extern cr0_init                                                    # CR0 assertions and setup (sources/arch/i386/runtime/control_register.c).

###############################################################################
# #                                CONSTANTS                                # #
###############################################################################

# Stack
.set STACK_ALIGN,                   16                              # 16 bytes. esp must be 16-byte aligned at each call (i386 System V ABI, as used by GCC).
.set STACK_SIZE,                    16 * 1024                       # 16 KiB. Same as osdev's Bare Bones: enough while the kernel has no deep recursion.

###############################################################################
# #                              MULTIBOOT (V1)                             # #
###############################################################################

# The MULTIBOOT (V1) header is made of three unsigned 32-bit fields:
#   Offset | Field    | Constant
#   0      | magic    | MULTIBOOT_V1_ID
#   4      | flags    | MULTIBOOT_V1_FLAGS
#   8      | checksum | MULTIBOOT_V1_CHECKSUM

# MULTIBOOT (V1) header placement in the kernel image.
.set MULTIBOOT_V1_HEADER_SEARCH_RANGE,  8 * 1024                    # The whole header must lie within the image's first 8 KiB (the bootloader scans no further).
.set MULTIBOOT_V1_HEADER_ALIGN,         4                           # The header must be 32-bit aligned (the bootloader only checks 4-byte boundaries).

# MULTIBOOT (V1) flags: one bit per service we can request from the bootloader.
.set MULTIBOOT_V1_FLAG_PAGE_ALIGN,      1 << 0                      # Load boot modules (grub.cfg `module` lines) on 4 KiB boundaries.
.set MULTIBOOT_V1_FLAG_MEMORY_INFO,     1 << 1                      # Report available RAM in multiboot_info (ebx): mem_lower/mem_upper + memory map.
.set MULTIBOOT_V1_FLAG_VIDEO_MODE,      1 << 2                      # Set a video mode and report it. Requires extra header fields (offsets 32-44).
.set MULTIBOOT_V1_FLAG_AOUT_KLUDGE,     1 << 16                     # Load using addresses from the header, not ELF. Requires extra header fields (offsets 12-28).

# MULTIBOOT (V1) header.
                                                                    # Magic number the bootloader scans for to identify a Multiboot (V1) header.
.set MULTIBOOT_V1_ID,                   0x1BADB002
                                                                    # Services we request from the bootloader (cf. flags above).
.set MULTIBOOT_V1_FLAGS,                MULTIBOOT_V1_FLAG_PAGE_ALIGN | MULTIBOOT_V1_FLAG_MEMORY_INFO
                                                                    # id + flags + checksum must equal 0 (mod 2^32), proving it's a real header.
.set MULTIBOOT_V1_CHECKSUM,             -(MULTIBOOT_V1_ID + MULTIBOOT_V1_FLAGS)

# MULTIBOOT (V1) validation.
.set MULTIBOOT_V1_BOOTLOADER_ID,        0x2BADB002                  # Left in eax by the bootloader on entry. Proves a Multiboot (V1) compliant bootloader loaded us, so the machine state follows the spec.

###############################################################################
# #                                  MACROS                                 # #
###############################################################################

.macro ASSERT_MULTIBOOT_V1 fail
    cmp eax, MULTIBOOT_V1_BOOTLOADER_ID                         # The bootloader leaves a magic number in eax to identify itself as Multiboot-compliant.
    jne \fail                                                   # If not equal, jump to the passed failure label.
.endm

###############################################################################
# #                                 SECTIONS                                # #
###############################################################################

# Multiboot header: searched for in the first 8 KiB of the kernel file.
.section .multiboot, "a"                                        # Make the .multiboot section allocatable ("a").

    .balign MULTIBOOT_V1_HEADER_ALIGN, 0                            # Pad with zero bytes up to the spec's required alignment.
multiboot_header:
    .long MULTIBOOT_V1_ID                                           # Emit MULTIBOOT_V1_ID as a 4-byte double word in the resulting object file.
    .long MULTIBOOT_V1_FLAGS                                        # Emit MULTIBOOT_V1_FLAGS as a 4-byte double word in the resulting object file.
    .long MULTIBOOT_V1_CHECKSUM                                     # Emit MULTIBOOT_V1_CHECKSUM as a 4-byte double word in the resulting object file.

# The program's actual executable code.
.section .text

    .balign BASE_ALIGN                                              # Align function entry.
    .global kernel_init                                             # Export the symbol (entry point expected by the linker script).
kernel_init:                                                        # void kernel_init(void) __attribute__((noreturn))
    cli                                                             # Disable interrupts. Multiboot should guarantee it.
    cld                                                             # Clear Direction Flag: the ABI requires it on function entry, Multiboot leaves it undefined.
    mov esp, offset stack_top                                       # Point esp to the top of our stack (it grows downward).
    xor ebp, ebp                                                    # Set ebp to 0 to indicate no previous stack-frame.
    ASSERT_MULTIBOOT_V1 kernel_halt                                 # eax still holds the bootloader's magic (untouched above).
    call cr0_init                                                   # Assert and set CR0.
    call kernel_main                                                # Hand control over to the C kernel.
    call kernel_halt                                                # If kernel_main ever returns, halt the CPU for good.
DECLARE_AS_FUNCTION kernel_init

# Read-only data (constants, string literals).
.section .rodata

# Initialized read-write data.
.section .data

# Uninitialized read-write data (zeroed at startup).
.section .bss

    .balign STACK_ALIGN                                             # Align the stack on STACK_ALIGN bytes.
stack_bottom:                                                       # Lowest address of the stack: esp must never go below it (overflow).
    .skip STACK_SIZE                                                # Reserve STACK_SIZE uninitialized bytes for the kernel's stack.
stack_top:                                                          # Highest address of the stack. esp starts here.
