# Descriptor Tables (DT)

## What is a Segment Descriptor ?

It is a 64-bit entry that describes a memory segment to the CPU.

Its layout became fragmented over time for backwards compatibility reasons, but the fields stay
the same. The full layout can be found [here](https://wiki.osdev.org/Global_Descriptor_Table).

In 32-bit mode:
- **Base** *(32 bits: [16 + 8 + 8] bits)*: represents the start address of the segment.
- **Limit** *(20 bits: [16 + 4] bits)*: represents the last valid offset relative to the base of the segment. The default unit is bytes *(max 1 MiB)* but can be set to 4 KiB pages through the Granularity flag *(max 4 GiB)*.
- **Access Byte** *(8 bits)*: represents the segment's type, state and permissions: *[Present, Descriptor Privilege Level, Descriptor Type, Executable, Direction/Conforming, Readable/Writable, Accessed]*. Please visit [this](https://wiki.osdev.org/Global_Descriptor_Table) link for more details.
- **Flags** *(4 bits)*: represents how the segment is interpreted: *[Granularity, Size, Long Mode, Available]*. Please visit [this](https://wiki.osdev.org/Global_Descriptor_Table) link for more details.

## What is a Descriptor Table ?

It is an array of 8-byte descriptors. Mostly [Segment Descriptors](#what-is-a-segment-descriptor-), but potentially also System Descriptors and Gate Descriptors.

## How are Descriptor Tables used ?

[Descriptor Tables](#what-is-a-descriptor-table-) live in memory.
The CPU finds each one through a dedicated register.

There are two types of **Descriptor Registers**.

The first type holds the table's address directly. They are 48 bits wide:
- `GDTR`: refers to the **Global Descriptor Table** *(`[Limit: 16 bits][Base: 32 bits]`)*, loaded with the `lgdt` instruction.
- `IDTR`: refers to the **Interrupt Descriptor Table** *(`[Limit: 16 bits][Base: 32 bits]`)*, loaded with the `lidt` instruction.

The second type holds a selector into the GDT, like **Segment Registers**. They are over 80 bits wide *(16 visible bits + a hidden cache, filled by the CPU on load)*:
- `LDTR`: refers to the **Local Descriptor Table** *(`[Selector: 16 bits]`)*, loaded with the `lldt` instruction.
- `TR`: refers to the **Task State Segment** *(`[Selector: 16 bits]`)*, loaded with the `ltr` instruction. Not a table, but found the same way.

## What are Segment Registers ?

Software never looks up **Segment Descriptors** by itself.
The CPU caches them inside **Segment Registers** with their affiliated **Selectors**.

The CPU provides 6 **Segment Registers**:
- `CS` *(Code Segment)*: refers to the executable code segment. Used for every instruction fetch.
- `DS` *(Data Segment)*: refers to a data segment. Default for memory reads/writes, and source of string instructions.
- `SS` *(Stack Segment)*: refers to the stack segment. Used by instructions such as `push`, `pop`.
- `ES` *(Extra Segment)*: refers to a secondary data segment. Always the destination of string instructions.
- `FS`: no fixed role. Used only when an instruction names it explicitly. Often used for thread-local storage.
- `GS`: no fixed role. Used only when an instruction names it explicitly. Often used for thread-local storage or per-CPU kernel data.

Each **Segment Register** is CPU specific in size *(over 80 bits)* and contains two parts:
- **Selector** - 16 bits: identifies a [Segment Descriptor](#what-is-a-segment-descriptor-) in the GDT or LDT. Modifiable by the program.
- **Segment Descriptor Cache** - over 64 bits: a decoded copy of the referenced [Segment Descriptor](#what-is-a-segment-descriptor-). Private to the CPU, which fills it when a selector is loaded.

A **Selector** is a 16-bit value built the following way:
- **RPL** - 2 bits: Requested Privilege Level *(ring 0–3)*. It can't grant more privilege than your Current Privilege Level *(`CPL`)*. The CPU always uses the less privileged of the two.
- **TI** - 1 bit: Table Indicator *(0 = GDT, 1 = LDT)*.
- **Index** - 13 bits: entry number in the table *(descriptor at `table base + Index × 8`)*.
```txt
+-----------------------+------------+--------------+
|   Index (13 bits)     | TI (1 bit) | RPL (2 bits) |
|     bits 15 - 3       |    bit 2   |  bits 1 - 0  |
+-----------------------+------------+--------------+
```

The CPU derives the used **Segment Register** from the instruction's machine code bytes. In **ASM**, you can, for some instructions, select one explicitly using a dedicated prefix *(ex: `mov eax, es:[eax]`)*.

## What is the GDT ?

The GDT is a feature of x86 **protected mode**. Its intent is to hold the system-wide shared [Segment Descriptors](#what-is-a-segment-descriptor-).

A Multiboot (V1) bootloader switches the CPU to protected mode *(as verified by [cr0.c](../kernel/sources/arch/i386/control_registers/cr0.c))* before jumping to our kernel. It provides permissive usable [Segment Registers](#what-are-segment-registers-) but `GDTR` may be invalid. This implies the kernel must set up its own GDT before reloading any [Segment Register](#what-are-segment-registers-).

Its first entry must be the **null descriptor**: it is filled with zeroes. The CPU never reads it. Its intent is to indicate *missing segments*. Accessing memory through it raises a fault.

#### How to load the GDTR ?

This is done with the ASM `lgdt` instruction.
It only updates `GDTR` *(Global [Descriptor Table](#what-is-a-descriptor-table-) Register)*. It doesn't reload the dependent [Segment Registers](#what-are-segment-registers-).

Its operand is a memory location holding a 6-byte **GDTR** structure, which can be represented the following way in C:
```c
struct gdtr_s {
  uint16_t    limit;        /* The offset to the end of the table (its size in bytes, minus 1). */
  uint32_t    base;         /* The address of the start of the table (its first entry). */
} __attribute__((packed));  /* Prevents the compiler from adding unwanted padding. */
```

#### How to reload the Segment Registers ?

Each [Segment Register](#what-are-segment-registers-) must be rewritten individually.
This implies rewriting its **Selector**, which triggers the CPU's descriptor lookup and reloads the register's hidden cache *(only accessible to the CPU)*.

For most of the [Segment Registers](#what-are-segment-registers-) *(`DS`, `ES`, `FS`, `GS`, `SS`)*, we can use the `mov` instruction.
`mov` doesn't accept an immediate value as the source when the destination is a Segment Register, thus we must use a temporary register for it.
```asm
mov     ax, SELECTOR      # Load the full Selector (Index << 3 | TI << 2 | RPL) into a temporary register.
                          # The Index is the entry's position in the table (0 being the null descriptor).
mov     SREG, ax          # Copy it into the intended Segment Register (ds, es, fs, gs, ss).
```

`CS` is particular: together with `EIP`, it states where the next instruction is fetched from.  
We must write `CS` and `EIP` at the same time, in one instruction, to avoid fetching the next instruction from a half-updated address.  
A far `jmp` was originally meant to reach code in another segment, which requires changing `CS` and `EIP` together, in a single instruction. That is exactly what we need here.
```asm
ljmp    SELECTOR:OFFSET   # Load SELECTOR into CS and OFFSET into EIP.
                          # OFFSET must be defined relative to the base of the segment SELECTOR points to.

                          # Per the Multiboot spec, the bootloader's code segment has a base of 0.
                          # If SELECTOR's segment base is 0 too, labels keep the same offset
                          # and can be used transparently.
                          # If not, the offset must be computed as label - base.
```

## What is the IDT ?

TODO...
