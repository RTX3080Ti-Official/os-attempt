#include "idt.h"
#include "../drivers/io.h"

idt_gate_t idt[256];
idt_register_t idt_reg;

extern void keyboard_handler_asm();
extern void common_interrupt_handler();

void set_idt_gate(int n, uint32_t handler) {
    idt[n].low_offset = (uint16_t)(handler & 0xFFFF);
    idt[n].sel = 0x08;
    idt[n].always0 = 0;
    idt[n].flags = 0x8E; 
    idt[n].high_offset = (uint16_t)((handler >> 16) & 0xFFFF);
}

void init_idt() {
    for (int i = 0; i < 256; i++) {
        set_idt_gate(i, (uint32_t)common_interrupt_handler);
    }

    port_byte_out(0x20, 0x11); port_byte_out(0xA0, 0x11);
    port_byte_out(0x21, 0x20); port_byte_out(0xA1, 0x28);
    port_byte_out(0x21, 0x04); port_byte_out(0xA1, 0x02);
    port_byte_out(0x21, 0x01); port_byte_out(0xA1, 0x01);
    port_byte_out(0x21, 0x0);  port_byte_out(0xA1, 0x0);

    set_idt_gate(33, (uint32_t)keyboard_handler_asm);

    idt_reg.base = (uint32_t)&idt;
    idt_reg.limit = 256 * sizeof(idt_gate_t) - 1;
    __asm__ __volatile__("lidt (%0)" : : "r" (&idt_reg));
    
    __asm__ __volatile__("sti");
}