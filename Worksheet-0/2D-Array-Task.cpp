#include <stdio.h>

// Function to print a 2D array using a pointer
void print_array(int *arr, int width, int height)
{
    // Loop through each row
    for (int row = 0; row < height; row++)
    {
        // Loop through each column
        for (int column = 0; column < width; column++)
        {
            // Calculate the position of the element in memory
            printf("%d ", *(arr + (row * width) + column));
        }

        // Move to a new line after each row
        printf("\n");
    }
}

int main(void)
{
    // Create a 2D array with 2 rows and 3 columns
    int arr[2][3] = {
        {1, 2, 3},
        {4, 5, 6}
    };

    // Call the function, passing the array and its dimensions
    print_array(&arr[0][0], 3, 2);

    return 0;
}
