.ifndef ARCH_I386_ASM_INC
.set ARCH_I386_ASM_INC, 1

# Default alignment, in bytes. Most x86 CPUs fetch instructions in 16-byte blocks.
.set BASE_ALIGN, 16

# Export the code block as a FUNCTION.
# Must be placed right after the function's last instruction.
.macro DECLARE_AS_FUNCTION name
    .type \name, @function
    .size \name, . - \name
.endm

.endif # ARCH_I386_ASM_INC
