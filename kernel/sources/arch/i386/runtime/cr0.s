# Role:
#   Our Kernel's CR0 (control register 0) setup:
#   - Asserts what the bootloader guarantees.
#   - Sets every other flag to an explicit predictable value.
#
# Requirements:
#   - Must be called once the stack is set (due to calling sequence).
#   - Must halt the CPU if an assertion fails.
#
# Documentation:
#   - https://wiki.osdev.org/CPU_Registers_x86#CR0
#   - Intel SDM, Vol. 3A, section 2.5 (Control Registers).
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

.extern kernel_halt                                                 # Final CPU state, never returns (sources/arch/i386/runtime/halt.s).

###############################################################################
# #                                CONSTANTS                                # #
###############################################################################

# CR0 flags.
.set CR0_PE,                        1 << 0                          # Protection Enable (PE): when set, activates the CPU's protected mode (segment privileges and limits).
.set CR0_MP,                        1 << 1                          # Monitor Coprocessor (MP): when set with CR0_TS, x87 WAIT/FWAIT operations raise a "Device Not Available" (#NM) exception.
.set CR0_EM,                        1 << 2                          # Emulation (EM): when set, x87 instructions raise a "Device Not Available" (#NM) exception and MMX/SSE an "Invalid Opcode" (#UD) exception.
.set CR0_TS,                        1 << 3                          # Task Switched (TS): when set, any x87/MMX/SSE instruction raises a "Device Not Available" (#NM) exception.
.set CR0_ET,                        1 << 4                          # Extension Type (ET): when set, specifies the FPU is 387-compatible.
.set CR0_NE,                        1 << 5                          # Numeric Error (NE): when set, x87 errors raise an "x87 Floating-Point Error" (#MF) exception instead of the legacy IRQ 13 hardware interrupt.
.set CR0_WP,                        1 << 16                         # Write Protect (WP): when set with CR0_PG, ring 0 cannot write to read-only pages either.
.set CR0_AM,                        1 << 18                         # Alignment Mask (AM): when set, ring 3 code can opt in to alignment checks. In that case, misaligned memory accesses raise an "Alignment Check" (#AC) exception.
.set CR0_NW,                        1 << 29                         # Not Write-through (NW): when set with CR0_CD, writes that hit the cache no longer reach memory. When set without CR0_CD, writing CR0 raises a "General Protection" (#GP) exception.
.set CR0_CD,                        1 << 30                         # Cache Disable (CD): when set, the CPU stops filling new cache lines (existing lines are still used).
.set CR0_PG,                        1 << 31                         # Paging (PG): when set with CR0_PE, addresses are translated through page tables, with per-page permissions.

###############################################################################
# #                                  MACROS                                 # #
###############################################################################

# Operate on a register holding a copy of CR0.

.macro ASSERT_FLAG_SET register, flag, fail                     # Jump to `fail` if `flag` is 0.
    test \register, \flag
    jz \fail
.endm

.macro ASSERT_FLAG_CLEAR register, flag, fail                   # Jump to `fail` if `flag` is 1.
    test \register, \flag
    jnz \fail
.endm

.macro SET_FLAG register, flag                                  # Set `flag` to 1.
    or \register, \flag
.endm

.macro CLEAR_FLAG register, flag                                # Set `flag` to 0.
    and \register, ~(\flag)                                     # Parentheses: `flag` may be an expression.
.endm

###############################################################################
# #                                 SECTIONS                                # #
###############################################################################

# The program's actual executable code.
.section .text

    .balign BASE_ALIGN                                              # Align function entry on an instruction fetch block.
    .global setup_cr0                                               # Export the symbol (called from boot.s).
setup_cr0:                                                          # uint32_t setup_cr0(void).
    mov eax, cr0                                                    # Read control register 0 and store its value in eax.

    # Guaranteed by the bootloader.
    ASSERT_FLAG_SET   eax, CR0_PE, kernel_halt
    ASSERT_FLAG_CLEAR eax, CR0_PG, kernel_halt

    # Floating-point unit (FPU): enabled.
    CLEAR_FLAG        eax, CR0_EM
    CLEAR_FLAG        eax, CR0_TS
    SET_FLAG          eax, CR0_MP
    SET_FLAG          eax, CR0_NE
    fninit                                                          # Reset the FPU to a known state (its registers are undefined at boot).

    # Memory: CPU caching on, no extra access checks.
    CLEAR_FLAG        eax, CR0_WP
    CLEAR_FLAG        eax, CR0_AM
    CLEAR_FLAG        eax, CR0_NW
    CLEAR_FLAG        eax, CR0_CD

    mov cr0, eax                                                    # Write the new value to CR0.
    ret
DECLARE_AS_FUNCTION setup_cr0

# Read-only data (constants, string literals).
.section .rodata

# Initialized read-write data.
.section .data

# Uninitialized read-write data (zeroed at startup).
.section .bss
