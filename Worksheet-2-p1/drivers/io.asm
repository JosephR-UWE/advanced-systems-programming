
global outb

; outb - send a byte to an I/O port
;
; Stack:
; [esp + 8] = data byte
; [esp + 4] = I/O port
; [esp]     = return address

outb:
    mov al, [esp + 8]    ; Load the data byte into AL
    mov dx, [esp + 4]    ; Load the port address into DX
    out dx, al           ; Send the byte to the I/O port
    ret                  ; Return to the calling C function
