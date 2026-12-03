%include "asm_io.inc"

segment .data ; initialise variables with their outputs
    name_prompt db "Enter your name: ", 0
    number_prompt db "How many times should we print the welcome message? ", 0
    welcome1 db "Welcome, ", 0
    welcome2 db "!", 0
    error_msg db "Error: Please enter a number greater than 50 and less than 100.", 0

segment .bss
    name_buffer resb 32       ; Space for 31 characters + null terminator
    repeat_count resd 1       ; Stores how many times to print

segment .text
global asm_main

asm_main:
    pusha

    ; Ask the user for their name
    mov eax, name_prompt
    call print_string ; print result to screen

    ; Read the name one character at a time
    mov edi, name_buffer      ; edi points to the next available buffer position
    mov ecx, 0                ; ecx counts characters entered

name_loop:
    call read_char            ; Read one character into eax

    cmp eax, 10               ; compare against ASCII value 10, which is a newline
    je name_done              ;if user presses enter then jump to name_done

    cmp eax, 13               ; Also check for carriage return
    je name_done

    cmp ecx, 31               ; Have we reached the maximum name length?
    jae name_drain

    mov [edi], al             ; Store the character in the buffer
    inc edi                   ; Increment to the next buffer position
    inc ecx                   ; Increase character count

    jmp name_loop             ;jump to name looper at end

name_drain:
    ; Discard any remaining characters if the name is too long
    call read_char
    cmp eax, 10
    je name_done
    cmp eax, 13
    je name_done
    jmp name_drain

name_done:
    mov byte [edi], 0         ; Add null terminator to finish the string

    ; Ask how many times to print the welcome message
    mov eax, number_prompt
    call print_string
    call read_int

    mov [repeat_count], eax   ; Save the number entered

    ; Validate number is larger  than 50, if not jump to invalid number function
    cmp eax, 50
    jle invalid_number

    ; Validate number is less than 100, if not jump to invalid number function
    cmp eax, 100
    jge invalid_number
    ;now that the input validation is done the welcome loop can run
    ; welcome message loop
welcome_loop:
    mov eax, welcome1
    call print_string

    mov eax, name_buffer
    call print_string

    mov eax, welcome2
    call print_string
    call print_nl

    dec dword [repeat_count]  ; Decrease remaining repetitions by one each time
    cmp dword [repeat_count], 0
    jne welcome_loop          ; Repeat while count is not zero, jne = jump if not equal to 0

    jmp program_end

invalid_number:
    mov eax, error_msg
    call print_string
    call print_nl

program_end:
    popa
    mov eax, 0
    ret
