# Motherboard components

## Pluggable

### [CPU](https://en.wikipedia.org/wiki/Central_processing_unit):
- **Purpose**: reads and executes instructions, one by one, from memory: the firmware chip at power-on, then RAM once initialized.
- **Communicates with**: every component. Directly over dedicated links *(RAM: memory bus, GPU: PCIe)*, or through the chipset.
- **Initialization code**: stored in the firmware chip, plus microcode built into the CPU. Its behavior *(mode, memory protection, interrupts)* can be changed later through its own registers.

### [GPU](https://en.wikipedia.org/wiki/Graphics_processing_unit):
- **Purpose**: executes the same instructions on large amounts of data in parallel, from its own dedicated memory. Used for graphics or general computation.
- **Communicates with**: the CPU over a dedicated link *(PCIe)*, and a screen if any via dedicated ports.
- **Initialization code**: stored in a ROM chip on the GPU card itself, run by the firmware. For a GPU built into the CPU, stored in the firmware chip. Its display mode can be changed later through its registers.

### [RAM](https://en.wikipedia.org/wiki/Random-access_memory):
- **Purpose**: fast, temporary memory holding the running programs and their data.
- **Communicates with**: the CPU over a dedicated link *(memory bus)*, through the memory controller built into the CPU. Each stick's small spec chip is read by the firmware through the chipset.
- **Initialization code**: none on the stick. Stored in the firmware chip, which configures the memory controller using the stick's specs *(size, speed, timings)*. These settings are locked after startup.

### [Disk](https://en.wikipedia.org/wiki/Data_storage):
- **Purpose**: slow, persistent memory. Holds data and programs until copied into RAM *(such as the bootloader, the kernel...)*.
- **Communicates with**: the chipset over a dedicated cable or bus *(SATA)*, or the CPU directly over a dedicated link *(PCIe, for NVMe disks)*.
- **Initialization code**: the disk runs its own internal firmware. The firmware chip initializes the disk controller, the circuit turning the CPU's reads/writes into disk commands *(SATA: inside the chipset, NVMe: on the disk itself)*. The disk controller can be configured later through its registers.

## Embedded

### [Firmware chip](https://en.wikipedia.org/wiki/BIOS):
- **Purpose**: small flash memory storing the firmware *(BIOS/UEFI)*. Holds the CPU's very first instructions. Does nothing by itself.
- **Communicates with**: the chipset, over a small slow bus *(SPI)*. The CPU reaches it through the chipset.
- **Initialization code**: none. It holds the initialization code for the other components.

### [Chipset](https://en.wikipedia.org/wiki/Chipset):
- **Purpose**: communication hub for every component not linked directly to the CPU. It routes the CPU's reads/writes to the intended device using a map held in its own registers, written by the firmware at each boot. It also hosts common controllers *(USB, disks, interrupts, timer, clock)*.
- **Communicates with**: the CPU over a dedicated link, and the other components over their own buses.
- **Initialization code**: stored in the firmware chip. At power-on, its default routing already sends the CPU's first reads to the firmware chip. Its map can be changed later through its registers, except the parts the firmware locks.

### [Interrupt controller](https://en.wikipedia.org/wiki/Programmable_interrupt_controller):
- **Purpose**: collects and buffers signals from devices and notifies the CPU. It saves the CPU from polling each device constantly.
- **Communicates with**: the CPU over its dedicated interrupt input, and devices through messages over their existing communication lines *(PCIe)*, or over dedicated lines for legacy devices *(IRQ lines)*.
- **Location**: usually integrated into the **Chipset**, with a part inside the CPU on modern machines.
- **Initialization code**: stored in the firmware chip, for a default setup. Its signal mapping and masking can be changed later through its registers.

### [Timer](https://wiki.osdev.org/Programmable_Interval_Timer):
- **Purpose**: sends a signal at a fixed rate. When the computer is off, the date and time are kept by a separate battery-powered clock *([RTC / CMOS](https://wiki.osdev.org/CMOS))*.
- **Communicates with**: the interrupt controller, to send its signals, and the CPU through the chipset, to be configured.
- **Location**: usually integrated into the **Chipset**.
- **Initialization code**: stored in the firmware chip. Its rate can be changed later through its registers.

### [Keyboard controller](https://wiki.osdev.org/%228042%22_PS/2_Controller):
- **Purpose**: receives bytes from PS/2 devices *(legacy keyboards and mice)* and buffers them until read by the CPU. Each received byte is signaled to the CPU through the interrupt controller. For USB devices, PS/2 is emulated through code found in the firmware chip.
- **Communicates with**: PS/2 devices over dedicated cables, the interrupt controller to signal received bytes, and the CPU through the chipset.
- **Location**: usually integrated into the [Super I/O](https://en.wikipedia.org/wiki/Super_I/O) chip on desktops, or into the [embedded controller](https://en.wikipedia.org/wiki/Embedded_controller) on laptops. Can be omitted on modern machines.
- **Initialization code**: stored in the firmware chip. Its settings *(enabled devices, interrupts, key code translation)* can be changed later through its registers.
