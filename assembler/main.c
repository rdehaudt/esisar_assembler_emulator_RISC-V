#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "codage_binaire.h"
#include "fct_assembleur.h"


int main(int argc, char **argv) {
    
    /* ./riscv-assembler <ASSEMBLER INPUT> <HEX OUTPUT> */
    if(argc != 3) {
        printf("usage: ./riscv-assembler <ASSEMBLER INPUT> <HEX OUTPUT>\n");
        return 1;
    }

    char *asm_input_file = argv[1];
    char *hex_output_file = argv[2];

    FILE *file_in = fopen(asm_input_file,"r+");
    FILE *file_out = fopen(hex_output_file,"w+");

    assembleur(file_in, file_out);

    fclose(file_in);
    fclose(file_out);

    return 0;
}
