
#ifndef INCLUDE_INTERRUPTS_H
#define INCLUDE_INTERRUPTS_H

#include "types.h"

/* Holds the address and size of the IDT */
struct IDT
{
    u16int size;
    u32int address;
} __attribute__((packed));

/* Describes an individual interrupt handler */
struct IDTDescriptor
{
    u16int offset_low;
    u16int segment_selector;
    u8int reserved;
    u8int type_and_attr;
    u16int offset_high;
} __attribute__((packed));

/* Stores the CPU registers during an interrupt */
struct cpu_state
{
    u32int eax;
    u32int ebx;
    u32int ecx;
    u32int edx;
    u32int ebp;
    u32int esi;
    u32int edi;
} __attribute__((packed));

/* Stores information pushed onto the stack */
struct stack_state
{
    u32int error_code;
    u32int eip;
    u32int cs;
    u32int eflags;
} __attribute__((packed));

/* C-level interrupt handler */
void interrupt_handler(struct cpu_state cpu,
                       u32int interrupt,
                       struct stack_state stack);

/* IDT installation */
void interrupts_install_idt();

/* Assembly function declarations */
void load_idt(u32int idt_address);
void interrupt_handler_33();
void interrupt_handler_14();

#endif
