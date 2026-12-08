.ifndef ARCH_I386_MULTIBOOT_INC
.set ARCH_I386_MULTIBOOT_INC, 1

# The MULTIBOOT (V1) header is made of three unsigned 32-bit fields:
#   Offset | Field    | Constant
#   0      | magic    | MULTIBOOT_V1_ID
#   4      | flags    | MULTIBOOT_V1_FLAGS
#   8      | checksum | MULTIBOOT_V1_CHECKSUM

# MULTIBOOT (V1) header placement in the kernel image.
.set MULTIBOOT_V1_HEADER_SEARCH_RANGE,  8 * 1024                    # The whole header must lie within the image's first 8 KiB (the bootloader scans no further).
.set MULTIBOOT_V1_HEADER_ALIGN,         4                           # The header must be 32-bit aligned (the bootloader only checks 4-byte boundaries).

# MULTIBOOT (V1) flags: one bit per service we can request from the bootloader.
.set MULTIBOOT_V1_FLAG_PAGE_ALIGN,      1 << 0                      # Load boot modules on 4 KiB boundaries.
.set MULTIBOOT_V1_FLAG_MEMORY_INFO,     1 << 1                      # Report available RAM in multiboot_info (ebx): mem_lower/mem_upper + memory map.
.set MULTIBOOT_V1_FLAG_VIDEO_MODE,      1 << 2                      # Set a video mode and report it. Requires extra header fields (offsets 32-44).
.set MULTIBOOT_V1_FLAG_AOUT_KLUDGE,     1 << 16                     # Load using addresses from the header, not ELF. Requires extra header fields (offsets 12-28).

# MULTIBOOT (V1) header.
                                                                    # Magic number the bootloader scans for to identify a Multiboot (V1) header.
.set MULTIBOOT_V1_ID,                   0x1BADB002
                                                                    # Services we request from the bootloader (cf. flags above). The memory map is not read yet.
.set MULTIBOOT_V1_FLAGS,                MULTIBOOT_V1_FLAG_PAGE_ALIGN | MULTIBOOT_V1_FLAG_MEMORY_INFO
                                                                    # id + flags + checksum must equal 0 (mod 2^32), proving it's a real header.
.set MULTIBOOT_V1_CHECKSUM,             -(MULTIBOOT_V1_ID + MULTIBOOT_V1_FLAGS)

# MULTIBOOT (V1) validation.
.set MULTIBOOT_V1_BOOTLOADER_ID,        0x2BADB002                  # Left in eax by the bootloader on entry. Proves a Multiboot (V1) compliant bootloader loaded us, so the machine state follows the spec.

.macro ASSERT_MULTIBOOT_V1 fail
    cmp eax, MULTIBOOT_V1_BOOTLOADER_ID                         # The bootloader leaves a magic number in eax to identify itself as Multiboot-compliant.
    jne \fail                                                   # If not equal, jump to the passed failure label.
.endm

.endif # ARCH_I386_MULTIBOOT_INC
