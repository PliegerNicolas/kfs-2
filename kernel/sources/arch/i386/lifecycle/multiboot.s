# Role:
#   Our Kernel's boot protocol header:
#   - Lets a Multiboot (V1) bootloader recognize the kernel binary as compliant.
#   - Must lie within the image's first 8 KiB (placed first by ../linker/kernel.ld).
#
# Documentation:
#   - https://www.gnu.org/software/grub/manual/multiboot/multiboot.html#Header-layout
#   - https://wiki.osdev.org/Multiboot

###############################################################################
# #                              CONFIGURATION                              # #
###############################################################################

.intel_syntax noprefix                                              # Use Intel syntax.
.code32                                                             # Encode instructions for 32-bit protected mode.

###############################################################################
# #                                 INCLUDES                                # #
###############################################################################

.include "arch/i386/multiboot.inc"

###############################################################################
# #                                 SECTIONS                                # #
###############################################################################

# Multiboot header: searched for in the first 8 KiB of the kernel file.
.section .multiboot, "a"                                            # Make the .multiboot section allocatable ("a").

    .balign MULTIBOOT_V1_HEADER_ALIGN, 0                            # Pad with zero bytes up to the spec's required alignment.
multiboot_header:
    .long MULTIBOOT_V1_ID                                           # Emit MULTIBOOT_V1_ID as a 4-byte double word in the resulting object file.
    .long MULTIBOOT_V1_FLAGS                                        # Emit MULTIBOOT_V1_FLAGS as a 4-byte double word in the resulting object file.
    .long MULTIBOOT_V1_CHECKSUM                                     # Emit MULTIBOOT_V1_CHECKSUM as a 4-byte double word in the resulting object file.
