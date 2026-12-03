#include <stdio.h>

int main(void){
  // seperate tasks with text and line
 printf(" Array Task:\n------------------------------\n");
 // initialise array with size 3 and fill with values
 int array[3] = {10, 30, 2000};
 //intialise pointer for the array
 int * ptr_to_array;
// no & needed as we want a single value from the array, not the entire thing
 ptr_to_array = array;
 //use a for loop to iterate through the array and display the array + pointer, i is used as a counter
 for (int i = 0; i<3; i++) {
  //print value inside array
  printf("%d\n", ptr_to_array[i]);
  //print pointer for memory address
  printf("%p\n", (void *)(ptr_to_array + i));
 }
return 0;
}
