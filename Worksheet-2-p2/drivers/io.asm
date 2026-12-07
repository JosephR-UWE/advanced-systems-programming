
global outb
global inb

; inb, returns a byte from the given I/O port
; stack [esp + 4] the address of the I/O port
; [esp  ] the return address
; Send a byte to an I/O port
outb:
    mov al, [esp+8]
    mov dx, [esp+4]
    out dx, al
    ret

; Read a byte from an I/O port
inb:
    mov dx, [esp+4] ; move the address of the io port to the dx
    in al, dx  ; read a buyre fro the io port and store it
    movzx eax, al
    ret ;return read byte

