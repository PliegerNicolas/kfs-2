# KFS-2



KFS-2 builds on KFS-1 and adds the kernel's own **Global Descriptor Table (GDT)**

Documentation: [wiki.osdev.org](https://wiki.osdev.org/Expanded_Main_Page) 

## What this project actually implements

**GDT (the core of KFS-2)**
- **The GDT is placed at `0x800`** by the linker script.
- **The CPU state is checked at boot through CR0**: protected mode must be on, paging must be off.
- **There are 7 descriptors**: null, kernel code/data/stack (ring 0), user code/data/stack (ring 3). They follow a flat model.
- **Loading**: `lgdt` loads it, then every segment register is reloaded. `CS` is reloaded with a far jump.


**Inherited from KFS-1**: Multiboot boot through GRUB, a VGA text driver, 4 virtual screens (F1 to F4) with 200 lines of scrollback each, a PS/2 keyboard, `printk`, and a minimal shell.



## The Global Descriptor Table (GDT)

### What it is for

In 32-bit protected mode, the CPU never uses an address "as is". Every memory access goes through a **segment**: a region of memory described by
- a **base** (where it starts),
- a **limit** (how big it is),
- **access rights** (code or data, readable, writable, which privilege ring may use it).

The CPU finds these descriptions in a table in RAM: the **GDT**. It is the CPU's list of the memory areas the kernel allows, and of who may use them. It is also where the separation between **kernel (ring 0)** and **user (ring 3)** starts.

GRUB already switched to protected mode and left a GDT of its own, but nothing guarantees where it lives or what it contains. The kernel therefore installs its own GDT before relying on segmentation.

### The chain: linker → GDT → GDTR → segment registers

1. **The linker** defines the symbol `gdt = 0x800`: a fixed address in free low memory.
2. **`gdt_init()`** copies the 7 descriptors of `gdt_template` to that address.
3. **`lgdt`**  tells the CPU where the table is, by loading the **GDTR** register.
4. **The segment registers** are reloaded with **selectors**, which are indexes into the table. On each load, the CPU reads the descriptor and keeps a copy of it.

### The three building blocks

#### 1. GDTR: 

Use to know where the table is

```
 47                                   16 15                0
┌───────────────────────────────────────┬──────────────────┐
│           Base (32 bits)              │  Limit (16 bits) │
│           GDT ADDRES                  │                  |
│            = 0x00000800               │                  │
└───────────────────────────────────────┴──────────────────┘
       loaded withlgdt, read with sgdt
```


#### 2. Segment register:

```
          visible (16 bits)                    hidden, CPU-only (descriptor cache)
┌───────────────────────────────────┐   ┌──────────────┬──────────────┬─────────────────┐
│            Selector               │   │  Base 32 bit │ Limit 32 bit │ Access + flags  │
├────────────────────┬────┬─────────┤   │              │              │ (type, DPL, ...)│
│   Index (13 bits)  │ TI │   RPL   │   └──────────────┴──────────────┴─────────────────┘
│     bits 15..3     │ b2 │ b1..b0  │         filled by the CPU when the selector is loaded
└────────────────────┴────┴─────────┘         

 Index : entry number in the table (address = GDTR.base + Index × 8)
 TI    : 0 = GDT, 1 = LDT
 RPL   : Requested Privilege Level (0 = kernel, 3 = user)

 The CPU has 6 of them: `CS` (code), `SS` (stack), `DS` (data), and `ES`, `FS`, `GS` (extra data).
```
>Once a register is loaded, the CPU only uses its **cache**. It does not read the GDT again on each access. This is why changing the GDT has no effect until the registers are reloaded.

#### 3. Segment descriptor: 

```
 byte:   7          6                 5              4          3   2         1   0
┌──────────┬───────────────────┬──────────────┬──────────┬──────────────┬──────────────┐
│  Base    │ Flags  │  Limit   │ Access byte  │   Base   │     Base     │    Limit     │
│  31..24  │ G DB L │  19..16  │ P DPL S E DC │  23..16  │     15..0    │    15..0     │
│          │ AVL    │          │ RW A         │          │              │              │
└──────────┴───────────────────┴──────────────┴──────────┴──────────────┴──────────────┘

```

The base (32 bits) and the limit (20 bits) are split into several pieces for backward compatibility 

| Field | Meaning |
|---|---|
| **Base** | linear address where the segment starts |
| **Limit** | last valid offset; in bytes, or in 4 KiB pages if `G = 1` |
| **P** | present: loading a non-present segment raises a fault |
| **DPL** | privilege level of the segment: 0 = kernel, 3 = user |
| **S** | 1 = code/data segment, 0 = system segment (TSS, LDT, ...) |
| **E** | 1 = code (executable), 0 = data |
| **DC** | data: grows downward / code: callable from a lower privilege |
| **RW** | code: readable / data: writable |
| **A** | accessed: set by the CPU the first time the segment is loaded |
| **G** | granularity: the limit counts 4 KiB pages instead of bytes |
| **DB** | 32-bit segment (instead of 16-bit) |
| **L** | 64-bit code segment (long mode only) |

### This kernel's GDT

| # | Selector | Segment | Base | Limit | Access | Flags | Loaded in |
|---|---|---|---|---|---|---|---|
| 0 | `0x00` | null | — | — | `0x00` | `0x0` | — |
| 1 | `0x08` | kernel code | `0x0` | 4 GiB | `0x9A` (P, DPL 0, code, readable) | `0xC` | `CS` |
| 2 | `0x10` | kernel data | `0x0` | 4 GiB | `0x92` (P, DPL 0, data, writable) | `0xC` | `DS ES FS GS` |
| 3 | `0x18` | kernel stack | `0x0` | 4 GiB | `0x92` | `0xC` | `SS` |
| 4 | `0x23` | user code | `0x0` | 4 GiB | `0xFA` (P, DPL 3, code, readable) | `0xC` | — |
| 5 | `0x2B` | user data | `0x0` | 4 GiB | `0xF2` (P, DPL 3, data, writable) | `0xC` | — |
| 6 | `0x33` | user stack | `0x0` | 4 GiB | `0xF2` | `0xC` | — |


### The flat model

Every segment has **base 0** and covers **all 4 GiB**. Code, data and stack therefore all overlap the same memory, and a segment offset is equal to the linear address:

```
linear address = base + offset = 0 + offset = offset
```

Segmentation is thus "neutralized" as a way to split memory: it only keeps
- the **type checks** (you cannot write into a code segment),
- the **privilege levels** (ring 0 vs ring 3).


### How the CPU uses the GDT


Every memory access goes through a segment register . The CPU checks the access in two stages before it reaches the RAM:

```
 STAGE 1: once, when a selector is loaded into a segment register
 ─────────────────────────────────────────────────────────────────
   1. Does the index exist in the GDT?             no  → #GP
   2. Is the segment type right for this register? no  → #GP
   3. Is the current ring allowed to use it?       no  → #GP
   4. Is it present?  (P = 1)                      no  → #NP
         │
         └─► the descriptor (base, limit, rights) is copied
             into the register's hidden cache

 STAGE 2: on every access through that register
 ─────────────────────────────────────────────────────────────────
   5. Is the register loaded?  (not null)          no  → #GP
   6. Does the type allow this access?             no  → #GP
      (write → writable data, execute → code)
   7. Is the offset within the limit?              no  → #GP
         │
         v
   address = base + offset              (flat model: = offset)
         │
         v
        RAM    (paging off: this address goes straight to RAM)
```
## Building

The whole toolchain (cross-compiler, GRUB, xorriso, ...) lives in Docker. Nothing needs to be installed on the host besides Docker itself.

```sh
make        # builds the kernel binary and the bootable ISO (iso/kfs-2.iso)
make clean  # removes intermediate build files, keeps the final artefacts
make fclean # removes the kernel binary and the ISO too
make re     # fclean, then a full rebuild
make purge  # fclean, and also deletes the Docker images (next build starts from scratch)

# When running docker in rootless mode consider adding these environment variables:
# COMPILATION_TOOLCHAIN_USER=0:0
# ISO_TOOLCHAIN_USER=0:0
```

## Running it

Test the ISO in QEMU with KVM acceleration:

```sh
qemu-system-i386 -enable-kvm -cdrom iso/kfs-2.iso
```

If KVM is not available on the host, drop `-enable-kvm` and QEMU will fall back to software emulation (slower, but works anywhere).