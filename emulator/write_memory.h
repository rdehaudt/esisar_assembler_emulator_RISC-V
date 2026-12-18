#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>

void init_memory(FILE *input_file,int64_t *memory_emu);
void read_memory(int64_t *memory_emu, int64_t tab_registres[32][2],FILE *output_file);