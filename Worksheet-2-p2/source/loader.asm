
BITS 32

global loader

extern kmain

MAGIC_NUMBER equ 0x1BADB002
FLAGS        equ 0x0
CHECKSUM     equ -(MAGIC_NUMBER + FLAGS)

KERNEL_STACK_SIZE equ 4096

section .text
align 4

; Multiboot header
dd MAGIC_NUMBER
dd FLAGS
dd CHECKSUM

loader:
    ; Initialise the kernel stack
    mov esp, kernel_stack + KERNEL_STACK_SIZE

    ; Enter the C kernel
    call kmain

.loop:
    ; Remain here if kmain returns
    jmp .loop

section .bss
align 16

kernel_stack:
    resb KERNEL_STACK_SIZE

