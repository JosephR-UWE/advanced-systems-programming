#include "input.h"
#include "interrupts.h"
#include "pic.h"
#include "keyboard.h"
#include "framebuffer.h"
#include "io.h"

/* Number of entries in the Interrupt Descriptor Table */
#define IDT_ENTRIES 256

/* Kernel code segment selector */
#define KERNEL_CODE_SEGMENT 0x08

/* Interrupt gate attributes:
 * Present, ring 0, 32-bit interrupt gate.
 */
#define IDT_INTERRUPT_GATE 0x8E

/* The IDT contains 256 interrupt descriptors */
static struct IDTDescriptor idt_descriptors[IDT_ENTRIES];

/* Structure describing the IDT for the lidt instruction */
static struct IDT idt;


/*
 * Install an interrupt handler into an IDT entry.
 * The handler address is split into two 16-bit parts.
 */
static void idt_set_gate(u8int interrupt,
                         u32int handler_address)
{
    idt_descriptors[interrupt].offset_low =
        (u16int)(handler_address & 0xFFFF);

    idt_descriptors[interrupt].segment_selector =
        KERNEL_CODE_SEGMENT;

    idt_descriptors[interrupt].reserved = 0;

    idt_descriptors[interrupt].type_and_attr =
        IDT_INTERRUPT_GATE;

    idt_descriptors[interrupt].offset_high =
        (u16int)((handler_address >> 16) & 0xFFFF);
}


/*
 * Set up the IDT and configure the PIC for keyboard input.
 */
void interrupts_install_idt(void)
{
    u8int master_mask;

    /* Set the IDT limit and base address.
     * The limit is the table size minus one.
     */
    idt.size = (u16int)(sizeof(idt_descriptors) - 1);
    idt.address = (u32int)idt_descriptors;

    /* Install the keyboard handler at interrupt 33 */
    idt_set_gate(33, (u32int)interrupt_handler_33);

    /* Load the IDT into the CPU */
    load_idt((u32int)&idt);

    /* Remap the PIC hardware interrupts to vectors 32-47 */
    pic_remap(PIC_1_OFFSET, PIC_2_OFFSET);

    /* Unmask IRQ1, which is the keyboard interrupt */
    master_mask = inb(PIC_1_DATA);
    master_mask &= (u8int)~(1 << 1);
    outb(PIC_1_DATA, master_mask);
}


/*
 * General C interrupt handler called by interrupt_asm.asm.
 *
 * The register and stack structures are supplied by the
 * assembly handler. They are not needed for keyboard input
 * at this stage, but are part of the worksheet's interface.
 */

/*
 * General C interrupt handler called by interrupt_asm.asm.
 */
void interrupt_handler(struct cpu_state cpu,
                       u32int interrupt,
                       struct stack_state stack)
{
    u8int scan_code;
    char character;

    /* Avoid unused parameter warnings */
    (void)cpu;
    (void)stack;

    /* Handle the keyboard interrupt */
    if (interrupt == 33)
    {
        /* Read the keyboard scan code */
        scan_code = keyboard_read_scan_code();

        /* Convert the scan code into an ASCII character */
        character = keyboard_scan_code_to_ascii(scan_code);

        /* Ignore unsupported keys */
        if (character != 0)
        {
            /* Store the character in the input buffer */
            input_put(character);

            /* Echo the character to the framebuffer */
            if (character == '\b')
                fb_backspace();
            else
                fb_write_char(character);
        }
    }

    /* Tell the PIC that the interrupt has been handled */
    pic_acknowledge(interrupt);
}

