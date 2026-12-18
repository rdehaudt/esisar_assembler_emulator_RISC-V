#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include "execute_memory.h"


int decode_r_instruction(int64_t line_hex, int64_t tab_registres[32][2], int pc) {

    // rd, rs1 et rs2 indiquent des positions dans tab_registres
    int64_t rd = ((line_hex >> 7) % 32) & 0x000000000000001f;
    int64_t rs1 = ((line_hex >> 15) % 32) & 0x000000000000001f;
    int64_t rs2 = ((line_hex >> 20) % 32) & 0x000000000000001f; 

    // champ identification instruction 
    int64_t funct7 = ((line_hex >> 25) % 128)& 0x000000000000007f;
    
    if (funct7 == 0x20) {
        tab_registres[rd][0] = tab_registres[rs1][0] - tab_registres[rs2][0];
        tab_registres[rd][1] = 1;
    }
    
    else {
        tab_registres[rd][0] = tab_registres[rs1][0] + tab_registres[rs2][0];
        tab_registres[rd][1] = 1;
    }
    
    pc += 4;
    return pc;
}

int decode_y_instruction(int64_t line_hex, int64_t tab_registres[32][2], int pc) { // on rappelle que le type Y est pour addi

    int64_t rd = ((line_hex >> 7) % 32) & 0x000000000000001f;
    int64_t rs1 = ((line_hex >> 15) % 32) & 0x000000000000001f;

    int64_t immediate = (line_hex >> 20);
    immediate = (immediate << 52) >> 52;
    
    if (rd == 2) {
        tab_registres[rd][0] = tab_registres[rs1][0] + immediate/8; // car notre sp est directement en octet
    }
    
    else {
        tab_registres[rd][0] = tab_registres[rs1][0] + immediate;
    }
    tab_registres[rd][1] = 1;
    
    pc += 4;
    return pc;
}

int decode_b_instruction(int64_t line_hex, int64_t tab_registres[32][2],int pc) {

    int64_t rs2= ((line_hex >> 20) % 32) & 0x000000000000001f;
    int64_t rs1 = ((line_hex >> 15) % 32) & 0x000000000000001f;
    int64_t funct3 = ((line_hex >> 12) % 8)& 0x0000000000000007;
    
    int64_t imm1_to_4 = (line_hex >> 8) % 16;
    int64_t bit_11 = (line_hex >> 7) % 2;

    int64_t imm5_to_10 = (line_hex >> 25) % 32;
    int64_t bit_12 = (line_hex >> 31) % 2;

    int64_t immediate = ((bit_12 << 12) | (bit_11 << 11) | (imm5_to_10 << 5) | imm1_to_4) << 1;
    immediate = (immediate << 20) >> 20;

    // savoir le nom de l'instruction pour faire la bonne comparaison
    switch (funct3) {
        case 0x0 :
            if (tab_registres[rs1][0] == tab_registres[rs2][0]) {
                pc += immediate;
            }
            else {
                pc += 4;
            }
            break;
        case 0x1 :
            if (tab_registres[rs1][0] != tab_registres[rs2][0]) {
                pc += immediate;
            }
            else {
                pc += 4;
            }
            break;
        case 0x4 :
            if (tab_registres[rs1][0] < tab_registres[rs2][0]) {
                pc += immediate;
            }
            else {
                pc += 4;
            }
            break;
        case 0x5 :
            if (tab_registres[rs1][0] >= tab_registres[rs2][0]) {
                pc += immediate;
            }
            else {
                pc += 4;
            }
            break;
    }
    return pc;
}


int decode_j_instruction(int64_t line_hex, int64_t tab_registres[32][2], int pc) {

    int64_t rd = ((line_hex >> 7) % 32) & 0x000000000000001f;
    
    int64_t imm12_to_19 = (line_hex >> 12) % 256;
    int64_t bit_11 = (line_hex >> 20) % 2;
    int64_t imm1_to_10 = (line_hex >> 21) % 1024;
    int64_t bit_20 = (line_hex >> 31) % 2;

    int64_t immediate = ((bit_20 << 19) | (imm12_to_19 << 11) | (bit_11 << 10) | imm1_to_10) << 1;
    immediate = (immediate << 43) >> 43; // extension de signe

    tab_registres[rd][0] = pc + 4; // sp prend l'adr de retour
    tab_registres[rd][1] = 1;
    tab_registres[0][0] = 0;

    pc += immediate;
    return pc;
    
}    

// fonction qui décode une instruction de type S
int decode_s_instruction(int64_t line_hex,int64_t *memory_emu, int64_t tab_registres[32][2], int pc) {

    int64_t rs1 = ((line_hex >> 15) % 32)& 0x000000000000001f;
    int64_t rs2 = ((line_hex >> 20) % 32)& 0x000000000000001f;

    int64_t imm4_to_0 = (line_hex >> 7) % 32;
    int64_t imm11_to_5 = (line_hex >> 25) % 128;

    int64_t immediate = (imm11_to_5 << 5) | imm4_to_0;
    immediate = (immediate << 20) >> 20;

    memory_emu[tab_registres[rs1][0] + immediate/8] = tab_registres[rs2][0];

    pc += 4;
    return pc;
}

// fonction qui décode une instruction de type I (I désigne les load)
int decode_i_instruction(int64_t line_hex,int64_t *memory_emu, int64_t tab_registres[32][2], int pc) {

    int64_t rd = ((line_hex >> 7) % 32)& 0x000000000000001f;
    int64_t rs1 = ((line_hex >> 15) % 32)& 0x000000000000001f;

    int64_t immediate = (line_hex >> 20);
    immediate = (immediate << 20) >> 20; // val imm sur 12 bits, on fait une extension de signe de 20 bits, puis on ramène le bit de signe au début avec le décalage à droite

    tab_registres[rd][0] = memory_emu[tab_registres[rs1][0] + immediate/8];
    tab_registres[rd][1] = 1;

    pc += 4;
    return pc;
}   

// fonction qui décode une ligne assembleur
int decode_hex(int64_t line_hex,int64_t *memory_emu, int64_t tab_registres[32][2],int pc) {

    int64_t line_opcode = line_hex % 128; // récup 7 bits d'opcode
    line_opcode = line_opcode & 0x000000000000007f;
    switch (line_opcode) {
        case 0b0110011 :
            pc = decode_r_instruction(line_hex,tab_registres,pc);
            break;
        case 0b0010011 :
            pc = decode_y_instruction(line_hex,tab_registres,pc);
            break;
        case 0b0000011 :
            pc = decode_i_instruction(line_hex,memory_emu,tab_registres,pc);
            break;
        case 0b1100011 :
            pc = decode_b_instruction(line_hex,tab_registres,pc);
            break;
        case 0b0100011 :
            pc = decode_s_instruction(line_hex,memory_emu,tab_registres,pc);
            break;
        case 0b1101111 :
            pc = decode_j_instruction(line_hex,tab_registres,pc);
            break;   
        default :
            pc += 4;
            break;    
    }
    return pc;
}