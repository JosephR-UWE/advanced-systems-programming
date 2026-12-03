#include <stdio.h>

// Function to swap the values stored at two memory addresses
void swap(int *px, int *py)
{
    int tmp;

    tmp = *px;  // Store the value pointed to by px temporarily
    *px = *py;  // Copy the value pointed to by py into px
    *py = tmp;  // Put the original px value into py
}

int main(void)
{
    int a = 5;
    int b = 10;

    printf("Before swapping:\na = %d\nb = %d\n", a, b);

    swap(&a, &b); // Pass the memory addresses of a and b

    printf("\nAfter swapping:\na = %d\nb = %d\n", a, b);

    return 0;
}
