#include <stdio.h>

int main(void) {
   //Initialise variables
   int n;
   //Create a while loop so that if the user inputs an incorrect data type then it resets to here instead of crashing 
   while (1) {
    printf("Input a number, I will increase it by one using pointers!\n");
    
    //input validation, scanf reads the users keyboard inputs
    if (scanf("%d", &n) != 1){
     printf("That is not a number! Try Again\n");
     //clean input buffer so that it does not enter an infinite loop of failure
     int character;
     
     while ((character = getchar()) != '\n' && character != EOF) {
      
     }
      }
    else{
     int * ptr_to_n;
     ptr_to_n = &n;
     *ptr_to_n = *ptr_to_n + 1;
     printf("Your number plus one is: %d\n", *ptr_to_n); 
     break;
    }
  }
 return 0;
}
