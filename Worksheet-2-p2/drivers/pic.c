
#include "pic.h"
#include "io.h"

/*
 * Reconfigure the master and slave PICs so that their
 * hardware interrupts use vectors 32-47 instead of 0-15.
 */
void pic_remap(s32int offset1, s32int offset2)
{
    /* Begin PIC initialisation */
    outb(PIC_1_COMMAND, PIC_ICW1_INIT | PIC_ICW1_ICW4);
    outb(PIC_2_COMMAND, PIC_ICW1_INIT | PIC_ICW1_ICW4);

    /* Set the interrupt vector offsets */
    outb(PIC_1_DATA, (u8int)offset1);
    outb(PIC_2_DATA, (u8int)offset2);

    /* Configure the master/slave PIC connection */
    outb(PIC_1_DATA, 0x04);
    outb(PIC_2_DATA, 0x02);

    /* Set both PICs to 8086 mode */
    outb(PIC_1_DATA, PIC_ICW4_8086);
    outb(PIC_2_DATA, PIC_ICW4_8086);

    /* Mask all hardware interrupts until handlers are ready */
    outb(PIC_1_DATA, 0xFF);
    outb(PIC_2_DATA, 0xFF);
}

/*
 * Tell the PIC that an interrupt has been handled.
 */
void pic_acknowledge(u32int interrupt)
{
    /* Ignore interrupts that do not belong to either PIC */
    if (interrupt < PIC_1_OFFSET || interrupt > PIC_2_END)
    {
        return;
    }

    /*
     * Slave interrupts must be acknowledged by the slave
     * and then the master, because the slave connects to it.
     */
    if (interrupt >= PIC_2_OFFSET)
    {
        outb(PIC_2_COMMAND, PIC_ACKNOWLEDGE);
    }

    /* Acknowledge the master PIC */
    outb(PIC_1_COMMAND, PIC_ACKNOWLEDGE);
}

