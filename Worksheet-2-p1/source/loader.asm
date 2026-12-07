global loader  ; the entry symbol for ELF


; these tell NASM that the functions and variables are dfined elsewhere, in the C source file
extern kmain
extern sum_of_three
extern asm_sum_result

extern kmain   ; C kernel entry function

MAGIC_NUMBER equ 0x1BADB002 ; define the magic number constant
FLAGS        equ 0x0 ; multiboot flags
CHECKSUM     equ -MAGIC_NUMBER ; calculate the checksum
                                ; (magic number + checksum + flags should equal 0)

KERNEL_STACK_SIZE equ 4096 ; size of the kernel stack in bytes

section .text ;start of the text (code) section
align 4 ; code must be 4 byte aligned

dd MAGIC_NUMBER ;write the magic number to the machine
dd FLAGS ; the flags
dd CHECKSUM ; and the checksum

loader: ;the loader label (defined as entry point in linker script)
    mov esp, kernel_stack + KERNEL_STACK_SIZE ; initialise the stack

    sub esp, 4 ; reserve 4 bytes for stack alignment
    push dword 3 ; arg3
    push dword 2 ; arg2
    push dword 1 ; arg1
    call sum_of_three ; call the C function, result returned in eax
    add esp, 16 ; clean up the 12 argument bytes and 4 alignment bytes

    mov [asm_sum_result], eax ; store the returned result

    call kmain ; transfer control to the C kernel

.loop:
    jmp .loop ; loop forever

section .bss
align 16
kernel_stack: ; beginning of the kernel stack
    resb KERNEL_STACK_SIZE ; reserve memory for the kernel stack
