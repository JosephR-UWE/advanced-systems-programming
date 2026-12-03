#include <stdio.h>

int main(void){
 // initialise variables
   int number;
   int sum = 0;

  //open foo.txt in read mode
  FILE *file = fopen("foo.txt", "r");

  //check file opened correctly
   if (file == NULL){
    printf("ERROR opening file!\n");
    return 1;
  }
  //read numbers from file and calculate sum using while loop to scroll through text
  while (fscanf(file, "%d", &number) == 1) {
  sum += number;
  }
//close file and read result now that it's done
fclose(file);

printf("The sum of the numbers is: %d\n", sum);
return 0;

}
