#include <stdio.h>
#include <stdint.h>

char remove_ponct(char *nomFichier);
char *recup_instruction_name(char *line, char *name);
char type_instruction(char *line, char type_inst);
uint32_t r_instruction(char type_inst, char *name, char registres[3][30]);
uint32_t i_instruction(char type_inst, char registres[3][30]);
uint32_t y_instruction(char type_inst, char registres[3][30]);
uint32_t b_instruction(char type_inst, char *inst, char registres[3][30]);
uint32_t j_instruction(char type_inst, char registres[3][30]);
uint32_t s_instruction(char type_inst, char registres[3][30]);
void recup_registres(char *line, char registres[3][30], int nbr);
void assembleur(FILE *input_file, FILE *output_file);
