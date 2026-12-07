# Worksheet 2 Part 1 – Starting a Tiny Operating System

# Task 1 – Building a Minimal Operating System

The objective of Task 1 was to develop a minimal operating system kernel that boots from scratch using the GRUB bootloader.

The kernel is written in Assembly and performs one basic operation: placing the hexadecimal value `0xCAFEBABE` into the EAX register.

Unlike a conventional C program, this kernel does not rely on an existing operating system, standard C library or pre-existing C runtime environment. Instead, it must be assembled, linked and loaded independently.

The project uses NASM to assemble the code, GNU LD to link the kernel, GRUB to load it, and QEMU to emulate the machine and verify execution.

### 2. Project Structure

The following directory structure was created for the operating system:

```text
Worksheet-2-p1/
│
├── drivers/
│
├── source/
│   ├── loader.asm
│   ├── loader.o
│   └── link.ld
│
├── iso/
│   └── boot/
│       ├── grub/
│       │   ├── menu.lst
│       │   └── stage2_eltorito
│       └── kernel.elf
│
├── .gitignore
├── Makefile
├── README.md
├── kernel.elf
├── os.iso
└── logQ.txt
```

The `source` directory contains the Assembly loader and linker script. The `iso` directory contains the files required by GRUB to boot the kernel. The Makefile automates the build process.

### 3. Assembly Loader – loader.asm

The first component is the Assembly loader, which contains the Multiboot header and the instructions executed by the kernel.

The Multiboot header allows GRUB to identify the file as a valid operating system kernel.

The header contains three values:

- `MAGIC_NUMBER`: Identifies the kernel using the Multiboot specification.
- `FLAGS`: Specifies the Multiboot options required.
- `CHECKSUM`: Calculates the value required to make the sum of the header fields equal zero.

Relevant code:

```nasm
MAGIC_NUMBER equ 0x1BADB002
FLAGS        equ 0x0
CHECKSUM     equ -MAGIC_NUMBER

section .text
align 4

dd MAGIC_NUMBER
dd FLAGS
dd CHECKSUM
```

The `align 4` directive ensures that the header is aligned to a four-byte boundary. The `dd` directives reserve and initialise four-byte values in memory.

The loader itself is defined using the `loader` label:

```nasm
loader:
    mov eax, 0xCAFEBABE

.loop:
    jmp .loop
```

The `mov` instruction places `0xCAFEBABE` into the EAX register.

The infinite loop prevents the processor from continuing into uninitialised or unintended instructions after the value has been assigned.


<img src="./screenshots/AssemblerRunning2.png" alt="Assembler Running" width="700">

### 4. Linker Script – link.ld

The kernel requires a custom linker script because it is not being linked like a conventional application.

GRUB loads the kernel into memory at an address of at least `0x00100000` (1 MB). The linker script defines where the kernel sections should be placed.

The script begins with:

```ld
ENTRY(loader)

SECTIONS {
    . = 0x00100000;
```

`ENTRY(loader)` identifies the loader label as the executable entry point. This tells the linker where execution should begin.

The memory address `0x00100000` establishes the starting location for the kernel.

The script also defines the main sections:

- `.text` contains executable code.
- `.rodata` contains read-only data.
- `.data` contains initialised data.
- `.bss` contains uninitialised data.

The sections are aligned to 4 KB boundaries using `ALIGN (0x1000)`.

During testing, the ELF entry point initially showed `0x100000`, rather than the address of the actual loader instructions. This happened because the `ENTRY(loader)` directive was accidentally included inside an unclosed block comment. Correcting the comment allowed the linker to use the intended entry point, `0x10000c`.

<img src="./screenshots/Linkld.png" alt="Link File" width="700">

 The linker script defining the kernel's memory layout and loader entry point

### 5. GRUB Configuration

GRUB is used to load the kernel when the emulated machine starts.

The GRUB Legacy bootloader file `stage2_eltorito` was copied from:

```text
/opt/os/stage2_eltorito
```

into:

```text
iso/boot/grub/
```

A configuration file named `menu.lst` was also created:

```text
default=0
timeout=0

title os
kernel /boot/kernel.elf
```

This configuration selects the first boot entry, removes the boot menu delay, and tells GRUB to load the kernel from `/boot/kernel.elf`.

The resulting ISO directory contains the GRUB configuration, bootloader and compiled kernel.

### 6. Building the Kernel and ISO – Makefile

A Makefile was implemented to automate the build process.

Instead of manually running each compilation, linking and ISO creation command, the Makefile provides targets that manage the process.

The main build stages are:

1. Assemble `loader.asm` into `loader.o` using NASM.
2. Link `loader.o` using GNU LD to produce `kernel.elf`.
3. Copy the compiled kernel into the GRUB directory.
4. Copy the GRUB bootloader into the ISO directory if it is not already present.
5. Use `genisoimage` to create the bootable `os.iso` image.

The default `all` target builds the ISO:

```makefile
all: $(ISO)
```

The `run` target launches the ISO using QEMU:

```makefile
run: $(ISO)
	$(QEMU) -nographic -boot d -cdrom $(ISO) -m 32 -d cpu -D logQ.txt
```

This runs a 32-bit x86 machine with 32 MB of memory and records CPU execution information in `logQ.txt`.

A `clean` target was also included to remove generated build files, allowing the project to be rebuilt from scratch.

The Makefile means the entire build process can be performed using:

```bash
make
```

The operating system can then be launched using:

```bash
make run
```

<img src="./screenshots/Makefile.png" alt="Makefile" width="700">


# 7. Testing and Results – QEMU

QEMU was used to test the operating system without needing to boot the physical machine.

The kernel was launched using the Makefile's `run` target:

```bash
make run
```

QEMU was configured to record CPU execution information in `logQ.txt`.

After the kernel started, the processor repeatedly executed the infinite loop in the Assembly loader. This allowed the CPU register values to be inspected in the execution log.

The log was searched for the hexadecimal value `CAFEBABE`, confirming that the `mov` instruction had successfully changed the EAX register.

The result showed:

```text
EAX=CAFEBABE
```

This confirmed that GRUB successfully loaded the kernel, execution reached the loader instructions, and the expected value was written to EAX.

<img src="./screenshots/cafebabeproof.png" alt="cafebabeproof" width="700">

### 8. Conclusion

Task 1 successfully demonstrated the process of building and booting a minimal operating system kernel.

The implementation used NASM to assemble the loader, GNU LD to link the executable, GRUB to load the kernel and QEMU to emulate the machine.

The Makefile automated the build and execution process, making it easier to rebuild and test the operating system.

The successful appearance of `EAX=CAFEBABE` in the QEMU execution log confirmed that the kernel booted correctly and executed the intended Assembly instruction.

This provides the foundation for Task 2, where the kernel will be extended to execute C functions from Assembly.




# Task 2 – Calling C Functions from Assembly

# Objective

The objective of this task was to extend the kernel so that it could execute C functions called from Assembly. Following Chapter 3 of *The Little Book About OS Development*, I implemented the `sum_of_three` function and two additional C functions.

# 1. Initialising the stack and calling C

Before calling C code, the Assembly loader needs to initialise a stack. I reserved 4096 bytes in the `.bss` section and used the `ESP` register to point to the top of this reserved memory.

The loader was extended to call `sum_of_three` directly from Assembly. Its three arguments are pushed onto the stack in reverse order, following the 32-bit cdecl calling convention.

The function returns its result in the `EAX` register. I then store this result in the global C variable `asm_sum_result` so that it can be checked by the C kernel entry function.

<img src="./screenshots/loaderinfo.png" alt="Assembly loader info" width="700">

# 2. Implementing the C functions

I created `source/kmain.c` to contain the C functions and the kernel entry point.

The first function, `sum_of_three`, follows the example in Chapter 3 of the OS development book. It accepts three integer arguments and returns their sum.

I also implemented two additional functions:

- `multiply(int a, int b)` – multiplies two integers.
- `subtract(int a, int b)` – subtracts the second integer from the first.

<img src="./screenshots/kmain.ccontents.png" alt="C source code containing the three functions and kernel tests" width="700">

### 3. Testing the functions

The `kmain()` function tests the results of all three operations:

| Function | Arguments | Expected result |
|---|---|---:|
| `sum_of_three` | 1, 2, 3 | 6 |
| `multiply` | 6, 7 | 42 |
| `subtract` | 10, 4 | 6 |

The results are stored in global variables. If all three tests pass, `kmain()` returns `0x600DCAFE`. Otherwise, it returns `0xDEADBEEF`.

### 4. Extending the Makefile

The Makefile was extended to compile both the Assembly loader and the C source file.

GCC was configured to produce 32-bit freestanding code without relying on the standard C library or normal program startup files. The linker then combines both object files into the kernel executable.

<img src="./screenshots/Makefile.png" alt="Extended version of makefile now to also compile c source files" width="700">

### 5. Successful execution

I rebuilt the kernel and booted the ISO using QEMU. The CPU register log was inspected to verify the returned value.

The log contained `EAX=600DCAFE`, confirming that the three function tests passed successfully.

<img src="./screenshots/cafebabeproof.png" alt="QEMU CPU log showing the successful C function test result" width="700">

### Conclusion

This task demonstrated how Assembly and C can work together within a basic operating system kernel. I configured a stack, passed arguments from Assembly to a C function, received a return value through the EAX register, and successfully tested two additional C functions. The Makefile was also extended to automate the compilation, linking and ISO creation process.



## Task 3 – Framebuffer Driver

### Overview

Task 3 involved implementing a framebuffer driver to provide basic text-based output functionality for the operating system kernel.

The driver uses memory-mapped I/O to access the VGA text framebuffer and I/O ports to control the hardware cursor. The implementation was written in C, with a small Assembly helper used to communicate with the hardware I/O ports.

The framebuffer is located at memory address `0xB8000` and provides an 80-column by 25-row text display. Each character cell uses two bytes: one for the character and one for its foreground and background colour attributes.

### Project Structure

The following files were created for the framebuffer implementation:

- `drivers/framebuffer.c` – Contains the main framebuffer driver implementation.
- `drivers/framebuffer.h` – Declares the framebuffer functions available to the kernel.
- `drivers/io.asm` – Implements the Assembly `outb` function for writing data to hardware I/O ports.
- `drivers/io.h` – Declares the `outb` function for use by the C driver.

The existing `source/kmain.c` was also extended to test the framebuffer functionality.

### Framebuffer Implementation

The framebuffer driver provides the following functions:

| Function | Description |
|---|---|
| `fb_move(x, y)` | Moves the cursor to a specified column and row. |
| `fb_set_color(fg, bg)` | Sets the foreground and background text colours. |
| `fb_write_char(character)` | Writes an individual character to the framebuffer. |
| `fb_write_string(string)` | Displays a string of characters. |
| `fb_write_number(number)` | Converts and displays an integer, including negative values. |
| `fb_clear()` | Clears the framebuffer and resets the cursor position. |

The driver maintains its own cursor coordinates using `cursor_x` and `cursor_y`.

The cursor's linear position is calculated using:

`position = (y * 80) + x`

This position is then written to the VGA cursor registers using I/O ports `0x3D4` and `0x3D5`.

The foreground and background colours are combined into a single colour attribute byte. The foreground occupies the lower four bits, while the background occupies the upper four bits.

**Framebuffer driver implementation (`drivers/framebuffer.c`):**

<img src="./screenshots/Framebuffers.c.png" alt="Framebuffer C driver implementation" width="700">

### Assembly I/O Helper

The `io.asm` file implements the `outb` function.

This function allows the C framebuffer driver to send a byte of data to a hardware I/O port.

The Assembly implementation uses the `out` instruction, with the port address placed in the `DX` register and the data byte placed in the `AL` register.

This helper is used when updating the hardware cursor position.

**Assembly I/O helper (`drivers/io.asm`):**

<img src="./screenshots/Outbfunc.png" alt="Assembly outb function implementation" width="700">

### Makefile Integration

The Makefile was extended to compile the additional Assembly and C source files.

The new object files are included in the linking process to produce the final kernel executable. The C compilation rules also include the `drivers` directory so that the framebuffer header files can be located.

QEMU was configured to use Curses display mode, with a Telnet monitor connection to allow the emulator to be closed from a separate terminal.

**Updated Makefile showing the Task 3 changes:**

<img src="./screenshots/Makefileupdatet3.png" alt="Updated Makefile with framebuffer compilation, linking and QEMU configuration" width="700">

### Testing and Results

The kernel was extended to test the framebuffer functions directly.

The following functionality was tested:

1. String output – displaying text on the screen.
2. Integer output – displaying positive and negative numbers.
3. Cursor positioning – displaying text at specified coordinates.
4. Colour changes – changing the foreground text colour.
5. Screen clearing – removing existing text and resetting the cursor.
6. Newline handling – moving the cursor to the next row.
7. Boundary checking – ignoring invalid cursor coordinates.
8. Screen scrolling – moving existing rows upwards when the bottom of the display is reached.

The original Task 2 tests were also retained, checking the results of the Assembly-to-C function call, multiplication and subtraction.

**Initial framebuffer demonstration:**

<img src="./screenshots/T3runfirst.png" alt="Initial successful QEMU framebuffer demonstration" width="700">

**Additional testing – screen clearing, newline handling, boundary checking and scrolling:**

<img src="./screenshots/Scrolltestetc.png" alt="QEMU framebuffer edge case and scrolling tests" width="700">

### Building and Running

From the `Worksheet-2-p1` directory, the kernel can be rebuilt using:

```bash
make clean
make
```

The operating system can then be launched in QEMU using:

```bash
make run
```

The QEMU configuration uses Curses display mode and a Telnet monitor connection.

To exit QEMU, connect from a second terminal:

```bash
telnet localhost 45454
```

Then enter:

```text
quit
```

### Conclusion

The framebuffer driver successfully provides text output, integer conversion, cursor positioning, colour selection, screen clearing and scrolling functionality.

The implementation also demonstrates how C and Assembly can work together to interact with hardware through memory-mapped I/O and I/O ports.
