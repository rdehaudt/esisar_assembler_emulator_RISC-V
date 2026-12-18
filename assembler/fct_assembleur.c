#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "codage_binaire.h"
#include <stdlib.h>


char *remove_ponct(char *line) {
    
    int index = 0;

    if (line[0] == '\n') {
        line[0] = '\0';
    }
    
    while(line[index] != '\0') {

        if (line[0]  != '#') {
            if (line[index] == ',') {
                line[index] = line[index+1];
                int i = index+1;
                while (line[i] != '\0') {
                    line[i] = line[i+1];
                    i++;
                }
            }
            else if (line[index] == '(' || line[index] == ')') {
                line[index] = ' ';
            }
            index++;
        }
        else {
            line[0] = '\0';
        }
    }
    
    return line;
}

// récupération du nom de l'instruction
void recup_instruction_name(char *line, char *name) {

    int j = 0;
    while (line[j] != ' ') {
        name[j] = line[j];
        j++;
    }
    name[j] = '\0';
}

// Récup du type de l'instruction
char type_instruction(char *inst) {

    char type_inst;
    if ((!strcmp(inst,"add") || !strcmp(inst,"sub")) ) {
        type_inst = 'R';
    }
    else if ((!strcmp(inst,"addi") || !strcmp(inst,"li") || !strcmp(inst,"mv")) ) {
        type_inst = 'Y';
    }
    else if ((!strcmp(inst,"bne") || !strcmp(inst,"beq") || !strcmp(inst,"bge") || !strcmp(inst,"blt")) ) {
        type_inst = 'B';
    }
    else if (!strcmp(inst,"sd") ) {
        type_inst = 'S';
    }
    else if ( !strcmp(inst,"ld") ) {
        type_inst = 'I';
    }
    else {
        type_inst = 'J';
    }
    return type_inst;
}


// fonction qui encode une instruction de type R et retourne sa valeur binaire
uint32_t r_instruction(char type_inst, char *name, char registres[3][30]) {

    uint32_t r_opcode = opcode(type_inst);
    int funct7;
    int funct3 = 0b000;
    uint32_t assembly_line = 0x00000000;

    assembly_line += r_opcode;

    uint32_t rd = codage_registres(registres[0]);
    rd = rd << 7;
    assembly_line = assembly_line | rd;
    funct3 = funct3 << 12;
    assembly_line = assembly_line | funct3;

    uint32_t rs1 = codage_registres(registres[1]);
    rs1 = rs1 << 15;
    assembly_line = assembly_line | rs1;

    uint32_t rs2 = codage_registres(registres[2]);
    rs2 = rs2 << 20;
    assembly_line = assembly_line | rs2;

    if (!strcmp(name,"add") ) {
        funct7 = 0x00;
        funct7 = funct7 << 25;
        assembly_line = assembly_line | funct7;
    }

    else {
        funct7 = 0x20;
        funct7 = funct7 << 25;
        assembly_line = assembly_line | funct7;
    }

    return assembly_line;

}    

// fonction qui encode une instruction de type i et retourne sa valeur binaire (type I = ld)
uint32_t i_instruction(char type_inst, char registres[3][30]) {

    uint32_t i_opcode = opcode(type_inst);
    int funct3 = 0b011;
    uint32_t assembly_line = 0x00000000;
    
    assembly_line += i_opcode;

    uint32_t rd = codage_registres(registres[0]);
    rd = rd << 7;
    assembly_line = assembly_line | rd;
    funct3 = funct3 << 12;
    assembly_line = assembly_line | funct3;

    uint32_t rs1 = codage_registres(registres[2]);
    rs1 = rs1 << 15;
    assembly_line = assembly_line | rs1;

    uint32_t imm = codage_immediate(registres[1]);
    imm = imm << 20;
    assembly_line = assembly_line | imm;

    return assembly_line;

}

// fonction qui encode une instruction de type y et retourne sa valeur binaire (type Y = addi)
uint32_t y_instruction(char type_inst, char registres[3][30]) {

    uint32_t y_opcode = opcode(type_inst);
    int funct3 = 0b000;
    uint32_t assembly_line = 0x00000000;

    assembly_line += y_opcode;

    uint32_t rd = codage_registres(registres[0]);
    rd = rd << 7;
    assembly_line = assembly_line | rd;
    funct3 = funct3 << 12;
    assembly_line = assembly_line | funct3;

    uint32_t rs1 = codage_registres(registres[1]);
    rs1 = rs1 << 15;
    assembly_line = assembly_line | rs1;

    uint32_t imm = codage_immediate(registres[2]);
    imm = imm << 20;
    assembly_line = assembly_line | imm;

    return assembly_line;

}

// fonction qui encode une instruction de type b et retourne sa valeur binaire
uint32_t b_instruction(char type_inst, char *inst, char registres[3][30]) {

    uint32_t b_opcode = opcode(type_inst);
    int funct3 = 0b000;
    uint32_t assembly_line = 0x00000000;

    assembly_line += b_opcode;

    uint32_t imm_label = codage_immediate(registres[2]);
    uint32_t bit11 = (imm_label >> 11) % 2; // récupération du bit n°11
    uint32_t imm1 = (((imm_label >> 1) % 16) << 1) | bit11; // récup des bits 4 à 1 de imm_label, que l'on va "conctaéner" avec le bit n°11. On a donc le premier champ de la valeur imm 

    imm1 = imm1 << 7;
    assembly_line = assembly_line | imm1;

    // champ funct3
    if (!strcmp(inst,"beq") ) {
        funct3 = 0b000;
        funct3 = funct3 << 12;
        assembly_line = assembly_line | funct3;
    }

    else if (!strcmp(inst,"bne") ) {
        funct3 = 0b001;
        funct3 = funct3 << 12;
        assembly_line = assembly_line | funct3;
    }

    else if (!strcmp(inst,"bge") ) {
        funct3 = 0b101;
        funct3 = funct3 << 12;
        assembly_line = assembly_line | funct3;
    }

    else {
        funct3 = 0b100;
        funct3 = funct3 << 12;
        assembly_line = assembly_line | funct3;
    }

    uint32_t rs1 = codage_registres(registres[0]);
    rs1 = rs1 << 15;
    assembly_line = assembly_line | rs1;

    uint32_t rs2 = codage_registres(registres[1]);
    rs2 = rs2 << 20;
    assembly_line = assembly_line | rs2;

    // 2e partie val immédiate
    uint32_t imm2;
    uint32_t bit_n12 = (imm_label >> 12) % 2;
    imm2 = ((imm_label >> 5) % 64) | (bit_n12 << 6); // récup des bits 10 à 5 de imm_label, que l'on va "conctaéner" avec le bit n°12. On a donc le premier champ de la valeur imm
    imm2 = imm2 << 25;
    assembly_line = assembly_line | imm2;

    return assembly_line;
    
}

// fonction qui encode une instruction de type j et retourne sa valeur binaire
uint32_t j_instruction(char type_inst, char registres[3][30]) {

    uint32_t j_opcode = opcode(type_inst);
    uint32_t assembly_line = 0x00000000;

    assembly_line += j_opcode;

    // ajout de rd
    uint32_t rd = codage_registres(registres[0]);
    rd = rd << 7;
    assembly_line = assembly_line | rd;

    uint32_t imm_label = codage_immediate(registres[1]);
    uint32_t bit_n20 = (imm_label >> 20) % 2; // récupération du bit n°20
    uint32_t bit_n11 = (imm_label >> 11) % 2; // récupération du bit n°11
    uint32_t imm1_10_to_1 = ((imm_label >> 1) % 1024); // récup des bits 10 à 1 de imm_label
    uint32_t imm1_19_to_12 = (imm_label >> 12) % 256; // récup des bits 19 à 12 de imm_label

    uint32_t val_imm_cut = (bit_n20 << 19) | (imm1_10_to_1 << 9) | (bit_n11 << 8) | imm1_19_to_12;
    val_imm_cut = val_imm_cut << 12;

    assembly_line = assembly_line | val_imm_cut;

    return assembly_line;
    
}

// fonction qui encode une instruction de type S et retourne sa valeur binaire
uint32_t s_instruction(char type_inst, char registres[3][30]) {

    uint32_t s_opcode = opcode(type_inst);
    uint32_t funct3 = 0b011;
    uint32_t assembly_line = 0x00000000;

    assembly_line += s_opcode;

    uint32_t imm = codage_immediate(registres[1]);
    uint32_t imm_4_to_0 = imm % 32; // on garde les bits 0 à 4
    imm_4_to_0 = imm_4_to_0 << 7;
    assembly_line = assembly_line | imm_4_to_0;

    funct3 = funct3 << 12;
    assembly_line = assembly_line | funct3;

    uint32_t rs1 = codage_registres(registres[2]);
    rs1 = rs1 << 15;
    assembly_line = assembly_line | rs1;

    uint32_t rs2 = codage_registres(registres[0]);
    rs2 = rs2 << 20;
    assembly_line = assembly_line | rs2;

    uint32_t imm_11_to_5 = (imm >> 5) % 128; // on a que les bits 5 à 11 de la valeur immédiate
    imm_11_to_5 = imm_11_to_5 << 25;
    assembly_line = assembly_line | imm_11_to_5;

    return assembly_line;

}

void recup_registres(char *line, char registres[3][30], int nbr) {

    int index = 0;
    while (line[index] != ' ') {
        index++;
    }
    index++; // l'indice correspond a la position du premier registre

    for(int num=0;num <nbr; num++) {
        int j = 0;
        while ((line[index] != ' ') && (line[index] != '\0') && (line[index] != '\n')) {
            registres[num][j] = line[index]; // registers contient les noms des registres
            index++;
            j++;
        }
        registres[num][j] = '\0';
        index++;
    }
}

// fonction qui prend un fichier assembleur et retourne sa version binaire
void assembleur(FILE *input_file, FILE *output_file) {

    size_t nbr = 0;
    char *tab = NULL;
    
    while(!feof(input_file)) {
        ssize_t line;
        line = getline(&tab,&nbr,input_file);
        
        if (line == -1) {
            break;
        }
        else {
            remove_ponct(tab);
            if (tab[0] != '\0') {
                char name[10];
                recup_instruction_name(tab, name);
                char inst = type_instruction(name);
                uint32_t format_binaire;
                char registres[3][30];
                recup_registres(tab,registres,3);
                
                if (strcmp(name,"li") && strcmp(name,"mv") && strcmp(name,"j")) { // si la condition est vraie, ce n'est pas une pseudo instruction car strcmp retourne 0 lorsque les chaines sont égales
                    switch (inst) {

                        case 'R' : 
                        format_binaire = r_instruction(inst,name,registres);
                        break;

                        case 'I' : 
                        format_binaire = i_instruction(inst,registres);
                        break;

                        case 'Y' : 
                        format_binaire = y_instruction(inst,registres);
                        break;

                        case 'B' : 
                        format_binaire = b_instruction(inst,name,registres);
                        break;

                        case 'S' : 
                        format_binaire = s_instruction(inst,registres);
                        break;

                        case 'J' : 
                        format_binaire = j_instruction(inst,registres);
                        break;
                    }

                }
                else { 
                    if (!strcmp(name,"li")) {
                        strcpy(registres[2],registres[1]);
                        strcpy(registres[1],"zero");
                        format_binaire = y_instruction(inst,registres);
                    } 
                    else if (!strcmp(name,"mv")) {
                        strcpy(registres[2],"0");
                        format_binaire = y_instruction(inst,registres);
                    }
                    else { // pseudo instruction j
                        strcpy(registres[1],registres[0]);
                        strcpy(registres[0],"zero");
                        format_binaire = j_instruction(inst,registres);
                    }
                }
                fprintf(output_file,"%08x\n", format_binaire);
            } 
        }
    }
} 