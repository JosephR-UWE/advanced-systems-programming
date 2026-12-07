
# Tools
ASM = nasm
CC = gcc
LD = ld
ISO_TOOL = genisoimage
QEMU = qemu-system-i386

# Compiler flags for freestanding 32-bit C code
CFLAGS = -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
         -nostartfiles -nodefaultlibs -Wall -Wextra -Werror

# Output files
KERNEL = kernel.elf
ISO = os.iso

# Bootloader
LOADER = source/loader.asm
LOADER_OBJECT = source/loader.o

# C source files
C_SOURCE = source/kmain.c
C_OBJECT = source/kmain.o

INPUT_SOURCE = drivers/input.c
INPUT_OBJECT = drivers/input.o

TERMINAL_SOURCE = drivers/terminal.c
TERMINAL_OBJECT = drivers/terminal.o

FB_SOURCE = drivers/framebuffer.c
FB_OBJECT = drivers/framebuffer.o

PIC_SOURCE = drivers/pic.c
PIC_OBJECT = drivers/pic.o

INTERRUPTS_SOURCE = drivers/interrupts.c
INTERRUPTS_OBJECT = drivers/interrupts.o

KEYBOARD_SOURCE = drivers/keyboard.c
KEYBOARD_OBJECT = drivers/keyboard.o

# Assembly source files
IO_SOURCE = drivers/io.asm
IO_OBJECT = drivers/io.o

IDT_ASM_SOURCE = drivers/interrupt_handlers.asm
IDT_ASM_OBJECT = drivers/interrupt_handlers.o

INTERRUPT_ASM_SOURCE = drivers/interrupt_asm.asm
INTERRUPT_ASM_OBJECT = drivers/interrupt_asm.o

HARDWARE_IRQ_SOURCE = drivers/hardware_interrupt_enabler.asm
HARDWARE_IRQ_OBJECT = drivers/hardware_interrupt_enabler.o

# All object files
OBJECTS = $(LOADER_OBJECT) \
          $(C_OBJECT) \
          $(INPUT_OBJECT) \
          $(TERMINAL_OBJECT) \
          $(IO_OBJECT) \
          $(FB_OBJECT) \
          $(PIC_OBJECT) \
          $(INTERRUPTS_OBJECT) \
          $(KEYBOARD_OBJECT) \
          $(IDT_ASM_OBJECT) \
          $(INTERRUPT_ASM_OBJECT) \
          $(HARDWARE_IRQ_OBJECT)

LINKER_SCRIPT = source/link.ld
ISO_DIR = iso

# Default target: build the ISO
.PHONY: all run clean

all: $(ISO)

# Assemble the bootloader
$(LOADER_OBJECT): $(LOADER)
	$(ASM) -f elf $(LOADER) -o $(LOADER_OBJECT)

# Compile the input buffer
$(INPUT_OBJECT): $(INPUT_SOURCE) drivers/input.h drivers/types.h
	$(CC) $(CFLAGS) -Idrivers -c $< -o $@

# Compile the terminal
$(TERMINAL_OBJECT): $(TERMINAL_SOURCE) drivers/terminal.h drivers/framebuffer.h drivers/input.h drivers/types.h
	$(CC) $(CFLAGS) -Idrivers -c $< -o $@

# Compile the main kernel
$(C_OBJECT): $(C_SOURCE) drivers/framebuffer.h drivers/interrupts.h drivers/input.h drivers/terminal.h
	$(CC) $(CFLAGS) -Idrivers -c $(C_SOURCE) -o $(C_OBJECT)

# Assemble the I/O helper
$(IO_OBJECT): $(IO_SOURCE)
	$(ASM) -f elf $(IO_SOURCE) -o $(IO_OBJECT)

# Compile the framebuffer driver
$(FB_OBJECT): $(FB_SOURCE) drivers/framebuffer.h drivers/io.h
	$(CC) $(CFLAGS) -Idrivers -c $(FB_SOURCE) -o $(FB_OBJECT)

# Compile the PIC driver
$(PIC_OBJECT): $(PIC_SOURCE) drivers/pic.h drivers/types.h drivers/io.h
	$(CC) $(CFLAGS) -Idrivers -c $(PIC_SOURCE) -o $(PIC_OBJECT)

# Compile the interrupt manager
$(INTERRUPTS_OBJECT): $(INTERRUPTS_SOURCE) drivers/interrupts.h drivers/pic.h drivers/keyboard.h drivers/framebuffer.h drivers/io.h drivers/input.h
	$(CC) $(CFLAGS) -Idrivers -c $(INTERRUPTS_SOURCE) -o $(INTERRUPTS_OBJECT)

# Compile the keyboard driver
$(KEYBOARD_OBJECT): $(KEYBOARD_SOURCE) drivers/keyboard.h drivers/io.h drivers/types.h
	$(CC) $(CFLAGS) -Idrivers -c $(KEYBOARD_SOURCE) -o $(KEYBOARD_OBJECT)

# Assemble the IDT loader
$(IDT_ASM_OBJECT): $(IDT_ASM_SOURCE)
	$(ASM) -f elf $(IDT_ASM_SOURCE) -o $(IDT_ASM_OBJECT)

# Assemble the generic interrupt handler
$(INTERRUPT_ASM_OBJECT): $(INTERRUPT_ASM_SOURCE)
	$(ASM) -f elf $(INTERRUPT_ASM_SOURCE) -o $(INTERRUPT_ASM_OBJECT)

# Assemble the hardware interrupt controls
$(HARDWARE_IRQ_OBJECT): $(HARDWARE_IRQ_SOURCE)
	$(ASM) -f elf $(HARDWARE_IRQ_SOURCE) -o $(HARDWARE_IRQ_OBJECT)

# Link all object files into the kernel
$(KERNEL): $(OBJECTS) $(LINKER_SCRIPT)
	$(LD) -T $(LINKER_SCRIPT) -melf_i386 $(OBJECTS) -o $(KERNEL)

# Copy the kernel into the GRUB directory
$(ISO_DIR)/boot/kernel.elf: $(KERNEL)
	cp $(KERNEL) $(ISO_DIR)/boot/kernel.elf

# Copy the GRUB bootloader
$(ISO_DIR)/boot/grub/stage2_eltorito:
	cp /opt/os/stage2_eltorito $(ISO_DIR)/boot/grub/stage2_eltorito

# Create the bootable ISO
$(ISO): $(ISO_DIR)/boot/kernel.elf $(ISO_DIR)/boot/grub/stage2_eltorito iso/boot/grub/menu.lst
	$(ISO_TOOL) -R \
	-b boot/grub/stage2_eltorito \
	-no-emul-boot \
	-boot-load-size 4 \
	-A os \
	-input-charset utf8 \
	-quiet \
	-boot-info-table \
	-o $(ISO) \
	$(ISO_DIR)

# Run the ISO in QEMU using Curses display
run: $(ISO)
	$(QEMU) -display curses -monitor telnet::45454,server,nowait \
	-serial mon:stdio -boot d -cdrom $(ISO) -m 32 \
	-d cpu -D logQ.txt

# Remove generated files
clean:
	rm -f $(OBJECTS)
	rm -f $(KERNEL) $(ISO)
	rm -f $(ISO_DIR)/boot/kernel.elf
	rm -f $(ISO_DIR)/boot/grub/stage2_eltorito
	rm -f logQ.txt
