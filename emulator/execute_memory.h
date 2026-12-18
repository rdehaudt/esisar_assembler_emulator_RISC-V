#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>

int decode_r_instruction(int64_t line_hex, int64_t tab_registres[32][2], int pc);
int decode_y_instruction(int64_t line_hex, int64_t tab_registres[32][2], int pc);
int decode_b_instruction(int64_t line_hex, int64_t tab_registres[32][2],int pc);
int decode_j_instruction(int64_t line_hex, int64_t tab_registres[32][2], int pc);
int decode_s_instruction(int64_t line_hex,int64_t *memory_emu, int64_t tab_registres[32][2], int pc);
int decode_i_instruction(int64_t line_hex,int64_t *memory_emu, int64_t tab_registres[32][2], int pc);
int decode_hex(int64_t line_hex,int64_t *memory_emu, int64_t tab_registres[32][2],int pc);