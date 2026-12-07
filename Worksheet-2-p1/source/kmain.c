
#include "framebuffer.h"

/* Function from Chapter 3 of The Little Book About OS Development */
int sum_of_three(int arg1, int arg2, int arg3)
{
    return arg1 + arg2 + arg3;
}

/* Additional function: multiply two integers */
int multiply(int a, int b)
{
    return a * b;
}

/* Additional function: subtract the second integer from the first */
int subtract(int a, int b)
{
    return a - b;
}

/* Store the results so they can be inspected during testing */
volatile int asm_sum_result;
volatile int multiply_result;
volatile int subtract_result;

/* Main C entry point called by loader.asm */
int kmain(void)
{
    /* Run the original Task 2 tests */
    multiply_result = multiply(6, 7);
    subtract_result = subtract(10, 4);

    /* Clear the framebuffer */
    fb_clear();

    /* Display a heading */
    fb_set_color(15, 0);
    fb_move(0, 0);
    fb_write_string("Task 3 - Framebuffer Driver Test");

    /* Test string output */
    fb_set_color(10, 0);
    fb_move(0, 2);
    fb_write_string("String output: Working!");

    /* Test integer output */
    fb_set_color(14, 0);
    fb_move(0, 4);
    fb_write_string("Integer output: ");
    fb_write_number(12345);

    /* Test negative integer output */
    fb_move(0, 5);
    fb_write_string("Negative number: ");
    fb_write_number(-123);

    /* Test cursor positioning */
    fb_set_color(11, 0);
    fb_move(30, 8);
    fb_write_string("Cursor positioning works!");

    /* Test changing colours */
    fb_set_color(12, 0);
    fb_move(0, 10);
    fb_write_string("Colour changing works!");

    /* Display original Task 2 test results */
    fb_set_color(15, 0);
    fb_move(0, 13);
    fb_write_string("Task 2 tests:");

    fb_move(0, 14);
    fb_write_string("Assembly sum: ");
    fb_write_number(asm_sum_result);

    fb_move(0, 15);
    fb_write_string("Multiplication: ");
    fb_write_number(multiply_result);

    fb_move(0, 16);
    fb_write_string("Subtraction: ");
    fb_write_number(subtract_result);

    /* Test screen clearing */
    fb_move(0, 18);
    fb_write_string("This text should be cleared");

    fb_clear();

    fb_write_string("Clear test: passed!");

    /* Test newline handling */
    fb_write_string("\nNewline test: first line");
    fb_write_string("\nSecond line");

    /* Test invalid cursor coordinates */
    fb_move(0, 5);
    fb_write_string("Boundary test");

    fb_move(80, 0); /* Invalid column */
    fb_write_string(" - invalid X ignored");

    fb_move(0, 25); /* Invalid row */
    fb_write_string(" - invalid Y ignored");

    /* Test scrolling */
    fb_move(0, 22);
    fb_write_string("Scroll test line 1\n");
    fb_write_string("Scroll test line 2\n");
    fb_write_string("Scroll test line 3\n");

    /* Return success if the original tests pass */
    if (asm_sum_result == 6 &&
        multiply_result == 42 &&
        subtract_result == 6)
    {
        return 0x600DCAFE;
    }

    return 0xDEADBEEF;
}
