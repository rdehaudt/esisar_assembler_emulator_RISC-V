#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "execute_memory.h"
#include "write_memory.h"


int main(int argc, char **argv) {

    /* ./riscv-emulator <HEX INPUT> <EMULATION OUTPUT> */
    if(argc != 3) {
        printf("Usage: ./riscv-emulator <HEX INPUT> <EMULATION OUTPUT>\n");
        printf("error: invalid command\n");
        return 1;
    }

    char *hex_input_file = argv[1];
    char *emu_output_file = argv[2];

    int64_t tab_registres[32][2];
    int64_t *memory_emu = malloc(16384*sizeof(char));

    FILE *file_in = fopen(hex_input_file,"r+");
    FILE *file_out = fopen(emu_output_file,"w+");

    init_memory(file_in,memory_emu);
    read_memory(memory_emu,tab_registres,file_out);

    fclose(file_in);
    fclose(file_out);
    free(memory_emu);

    return 0;
}
