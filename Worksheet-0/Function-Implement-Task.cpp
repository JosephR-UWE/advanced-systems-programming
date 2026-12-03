#include <stdio.h>



//function to compare two arrays using pointers
int compare_arrays (int *array1, int *array2, int length) {

  //check if either pointer is NULL
   if (array1 == NULL ||  array2 == NULL){
  printf("One or both arrays are NULL");
  return 0;
  }
  // Loop through the arrays
  for (int i = 0; i < length; i++){
  //Compare corresponding elements
   if (*(array1 + i) != *(array2 + i)) {
    printf("Arrays do not match!");
    return 0;
   }
  }
 //if everything matches, return 1 all good
  return 1;
}

int main(void) {
  
 //initialise first array
 int array1[] = {10,20,30};
//initilialise seconds array
 int array2[] = {10, 20, 30};
//initialise third different array
 int array3[] = {10, 25, 30};
 //call the function and compare the arrays
 printf("Test1: %d\n", compare_arrays(array1, array2, 3));

 printf("Test2: %d\n", compare_arrays(array1, array3, 3));

 printf("Test3: %d\n", compare_arrays(NULL, array2, 3));

return 0;
}
