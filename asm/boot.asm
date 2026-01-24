[org 0x7c00]
KERNEL_OFFSET equ 0x1000

    mov [BOOT_DRIVE], dl    ; Save boot drive info
    mov bp, 0x9000          ; Set up the stack
    mov sp, bp

    call load_kernel        ; 1. Load C kernel from disk
    call switch_to_pm       ; 2. Switch to Protected Mode (never returns)
    jmp $                   ; Safety hang

; --- 16-bit Functions ---
load_kernel:
    mov bx, KERNEL_OFFSET   ; Destination memory address
    mov dh, 15              ; Number of sectors to read
    mov dl, [BOOT_DRIVE]
    call disk_load
    ret

[bits 16]
switch_to_pm:
    cli                     ; Clear interrupts
    lgdt [gdt_descriptor]   ; Load GDT
    mov ah, 0x00    ; BIOS video services
    mov al, 0x13    ; 320x200 256-color graphics
    int 0x10        ; Video Interrupt
    mov eax, cr0
    or eax, 0x1             ; Set Protected Mode bit
    mov cr0, eax
    jmp CODE_SEG:init_pm    ; Far jump to flush cache

; --- 32-bit Transition ---
[bits 32]
init_pm:
    mov ax, DATA_SEG        ; Update segments
    mov ds, ax
    mov ss, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    mov ebp, 0x90000        ; Update stack for 32-bit
    mov esp, ebp

    call KERNEL_OFFSET      ; JUMP TO C KERNEL
    jmp $

; --- Includes (Must be outside the main logic) ---
%include "asm/disk_load.asm"
%include "asm/gdt.asm"

; --- Data and Padding ---
BOOT_DRIVE db 0

times 510-($-$$) db 0
dw 0xaa55