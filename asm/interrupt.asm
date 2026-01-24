[bits 32]
[extern keyboard_handler]
global keyboard_handler_asm
global common_interrupt_handler

keyboard_handler_asm:
    pusha
    call keyboard_handler
    popa
    iret

common_interrupt_handler:
    pusha
    mov al, 0x20
    out 0x20, al
    out 0xA0, al
    popa
    iret