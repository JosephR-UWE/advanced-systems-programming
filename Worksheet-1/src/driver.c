//Function  implemented in assembly
//copied directly from sheet. A C program with main function that calls the assembler function


int __attribute__((cdecl)) asm_main(void);

//Function to call the assembly program

int main(void){
   int ret_status;

   ret_status = asm_main();

   return ret_status;
}

