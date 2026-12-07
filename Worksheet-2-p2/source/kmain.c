#include "framebuffer.h"
#include "interrupts.h"
#include "hardware_interrupt_enabler.h"
#include "input.h"
#include "terminal.h"

/* Main C entry point called by loader.asm */
int kmain(void)
{
    /* Clear the screen before starting the terminal */
    fb_clear();

    /* Initialise the keyboard input buffer */
    input_init();

    /* Display the operating system title */
    fb_set_color(15, 0);
    fb_write_string("Worksheet 2 - Operating System Terminal");
    fb_write_char('\n');
    fb_write_char('\n');

    /* Install the interrupt descriptor table and configure the PIC */
    interrupts_install_idt();

    /* Enable hardware interrupts so keyboard input can be received */
    enable_hardware_interrupts();

    /* Start the terminal command loop */
    terminal_run();

    return 0;
}
