# KFS-1

A minimal i386 kernel built from scratch.
No existing kernel, no libc: everything the kernel uses  is implemented in this repo.

Documentation: [wiki.osdev.org](https://wiki.osdev.org/Expanded_Main_Page)

## How a PC actually boots

Before touching this project, it helps to know the usual chain a PC goes through to reach a working OS.

```
+--------------------+
|   BIOS / firmware  |   power-on self-test, init minimal hardware
+--------------------+
           |
           v
+--------------------+
|        MBR         |   512-byte boot sector, loads a bigger bootloader
+--------------------+
           |
           v
+--------------------+
|        GRUB        |   reads grub.cfg, loads the kernel image,
|                     |   switches the CPU to 32-bit protected mode
+--------------------+
           |
           v
+--------------------+
|    kernel_init      |   boot.s: sets up the stack
+--------------------+
           |
           v
+--------------------+
|    kernel_main      |   main.c: this project's code starts here
+--------------------+
           |
           v
+--------------------+
|        Init         |   not implemented in this project (yet)
+--------------------+
```

1. **BIOS / firmware**
   Baked into the motherboard. Runs a power-on self-test, initializes the minimum hardware needed to boot, then hands control to the first bytes of a bootable device.

2. **MBR (Master Boot Record)**
   The first 512 bytes of the boot disk. Way too small to hold a real bootloader, so its only job is to load something bigger from disk 

3. **GRUB**
   The actual bootloader. It reads its own config file, finds the kernel image, loads it into memory, switches the CPU into 32-bit protected mode, and jumps to the kernel's entry point. GRUB can also make a disk (or ISO) directly bootable itself

4. **Kernel**
   From this point on, the OS is in charge. The kernel sets up a stack, initializes its own drivers (screen, keyboard, memory, ...), and starts running.

5. **Init**
   On a full OS, the kernel's last bootstrap step is to launch the first userspace process (PID 1), which in turn starts every other service. This project has no userspace yet: the kernel itself is the only thing that ever runs.

## What this project actually implements

- A Multiboot-compliant header and entry point so GRUB can find and load the kernel.
- A linker script placing the kernel at physical address 1 MiB, the standard load address for a freestanding x86 kernel.
- A small freestanding libc subset (`memcpy`, `memmove`, `memset`, `memcmp`, `strlen`, `strnlen`): no standard library is linked in, so anything the kernel needs has to exist in the repo.
- A VGA text-mode driver: writes directly to video memory at `0xB8000` and drives the hardware text cursor.
- A tty layer on top of it: 4 independent virtual screens (their own buffer, cursor and color), line wrapping, scrolling, backspace and tab handling.
- `printk`:  no-libc `printf`-style formatter (`%c %s %d %u %x %X %p %%`).
- A PS/2 keyboard driver: polling-based, scancode to ASCII translation, Shift and Caps Lock support, F1 to F4 switch between the 4 virtual screens.
- Packaging into a bootable GRUB ISO, runnable in QEMU/KVM.

Not implemented (yet): interrupts, paging, memory management, processes, an actual init. This is a bare-metal text demo, one step above "it boots and prints something."

## Building

The whole toolchain (cross-compiler, GRUB, xorriso, ...) lives in Docker. Nothing needs to be installed on the host besides Docker itself.

```sh
make        # builds the kernel binary (kernel/kfs-1) and the bootable ISO (iso/kfs-1.iso)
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
qemu-system-i386 -enable-kvm -cdrom iso/kfs-*.iso
```

If KVM is not available on the host, drop `-enable-kvm` and QEMU will fall back to software emulation (slower, but works anywhere).
