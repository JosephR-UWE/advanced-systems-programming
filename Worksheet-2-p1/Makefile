
# Tools
ASM = nasm
CC = gcc
LD = ld
ISO_TOOL = genisoimage
QEMU = qemu-system-i386

# Compiler flags for freestanding 32-bit C code
CFLAGS = -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
         -nostartfiles -nodefaultlibs -Wall -Wextra -Werror


# Files
KERNEL = kernel.elf
ISO = os.iso

LOADER = source/loader.asm
LOADER_OBJECT = source/loader.o

C_SOURCE = source/kmain.c
C_OBJECT = source/kmain.o

IO_SOURCE = drivers/io.asm
IO_OBJECT = drivers/io.o

FB_SOURCE = drivers/framebuffer.c
FB_OBJECT = drivers/framebuffer.o

LINKER_SCRIPT = source/link.ld
ISO_DIR = iso


# Default target: build the ISO
.PHONY: all run clean

all: $(ISO)

# Assemble the Assembly loader
$(LOADER_OBJECT): $(LOADER)
	$(ASM) -f elf $(LOADER) -o $(LOADER_OBJECT)

# Compile the C kernel
$(C_OBJECT): $(C_SOURCE) drivers/framebuffer.h
	$(CC) $(CFLAGS) -Idrivers -c $(C_SOURCE) -o $(C_OBJECT)


# Assemble the I/O helper
$(IO_OBJECT): $(IO_SOURCE)
	$(ASM) -f elf $(IO_SOURCE) -o $(IO_OBJECT)

# Compile the framebuffer driver
$(FB_OBJECT): $(FB_SOURCE) drivers/framebuffer.h drivers/io.h
	$(CC) $(CFLAGS) -Idrivers -c $(FB_SOURCE) -o $(FB_OBJECT)



# Link the Assembly and C object files into the kernel
$(KERNEL): $(LOADER_OBJECT) $(C_OBJECT) $(IO_OBJECT) $(FB_OBJECT) $(LINKER_SCRIPT)
	$(LD) -T $(LINKER_SCRIPT) -melf_i386 \
		$(LOADER_OBJECT) $(C_OBJECT) $(IO_OBJECT) $(FB_OBJECT) \
		-o $(KERNEL)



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
	rm -f $(LOADER_OBJECT) $(C_OBJECT) $(IO_OBJECT) $(FB_OBJECT)
	rm -f $(KERNEL) $(ISO)
	rm -f $(ISO_DIR)/boot/kernel.elf
	rm -f $(ISO_DIR)/boot/grub/stage2_eltorito
	rm -f logQ.txt


