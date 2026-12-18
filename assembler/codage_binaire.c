#include <stdio.h>
#include <string.h>
#include <stdint.h>


uint32_t codage_registres(char *reg) {

    uint32_t registre;
    if ((!strcmp(reg,"zero") || !strcmp(reg,"x0"))) {
        registre = 0b00000;
    }

    else if ((!strcmp(reg,"ra") || !strcmp(reg,"x1"))) {
        registre = 0b00001;
    }

     else if ((!strcmp(reg,"sp") || !strcmp(reg,"x2"))) {
        registre = 0b00010;
    }

     else if ((!strcmp(reg,"gp") || !strcmp(reg,"x3"))) {
        registre = 0b00011;
    }

     else if ((!strcmp(reg,"tp") || !strcmp(reg,"x4")) ) {
        registre = 0b00100;
    }

     else if ((!strcmp(reg,"t0") || !strcmp(reg,"x5")) ) {
        registre = 0b00101;
    }

     else if ((!strcmp(reg,"t1") || !strcmp(reg,"x6")) ) {
        registre = 0b00110;
    }

     else if ((!strcmp(reg,"t2") || !strcmp(reg,"x7")) ) {
        registre = 0b00111;
    }

     else if ((!strcmp(reg,"s0") || !strcmp(reg,"x8")) ) {
        registre = 0b01000;
    }

     else if ((!strcmp(reg,"s1") || !strcmp(reg,"x9")) ) {
        registre = 0b01001;
    }

     else if ((!strcmp(reg,"a0") || !strcmp(reg,"x10")) ) {
        registre = 0b01010;
    }

     else if ((!strcmp(reg,"a1") || !strcmp(reg,"x11")) ) {
        registre = 0b01011;
    }

     else if ((!strcmp(reg,"a2") || !strcmp(reg,"x12")) ) {
        registre = 0b01100;
    }

     else if ((!strcmp(reg,"a3") || !strcmp(reg,"x13")) ) {
        registre = 0b01101;
    }

     else if ((!strcmp(reg,"a4") || !strcmp(reg,"x14")) ) {
        registre = 0b01110;
    }

     else if ((!strcmp(reg,"a5") || !strcmp(reg,"x15")) ) {
        registre = 0b01111;
    }

     else if ((!strcmp(reg,"a6") || !strcmp(reg,"x16")) ) {
        registre = 0b10000;
    }

     else if ((!strcmp(reg,"a7") || !strcmp(reg,"x17")) ) {
        registre = 0b10001;
    }

     else if ((!strcmp(reg,"s2") || !strcmp(reg,"x18")) ) {
        registre = 0b10010;
    }

     else if ((!strcmp(reg,"s3") || !strcmp(reg,"x19")) ) {
        registre = 0b10011;
    }

     else if ((!strcmp(reg,"s4") || !strcmp(reg,"x20")) ) {
        registre = 0b10100;
    }

     else if ((!strcmp(reg,"s5") || !strcmp(reg,"x21")) ) {
        registre = 0b10101;
    }

     else if ((!strcmp(reg,"s6") || !strcmp(reg,"x22")) ) {
        registre = 0b10110;
    }

     else if ((!strcmp(reg,"s7") || !strcmp(reg,"x23")) ) {
        registre = 0b10111;
    }

     else if ((!strcmp(reg,"s8") || !strcmp(reg,"x24")) ) {
        registre = 0b11000;
    }

     else if ((!strcmp(reg,"s9") || !strcmp(reg,"x25")) ) {
        registre = 0b11001;
    }

     else if ((!strcmp(reg,"s10") || !strcmp(reg,"x26")) ) {
        registre = 0b11010;
    }

     else if ((!strcmp(reg,"s11") || !strcmp(reg,"x27")) ) {
        registre = 0b11011;
    }

     else if ((!strcmp(reg,"t3") || !strcmp(reg,"x28")) ) {
        registre = 0b11100;
    }

     else if ((!strcmp(reg,"t4") || !strcmp(reg,"x29")) ) {
        registre = 0b11101;
    }

     else if ((!strcmp(reg,"t5") || !strcmp(reg,"x30")) ) {
        registre = 0b11110;
    }

    else {
        registre = 0b11111;
    }

    return registre;
}


// fonction qui récupère la valeur de l'opcode d'une instruction donnée en paramètre
uint32_t opcode (char type) {

    uint32_t opcode_val = 0x00000000;
    switch (type) {

        case 'R' :
        opcode_val += 0b0110011;
        break;

        case 'I' :
        opcode_val += 0b0000011;
        break;

        case 'Y' :
        opcode_val += 0b0010011;
        break;

        case 'S' :
        opcode_val += 0b0100011;
        break;

        case 'B' :
        opcode_val += 0b1100011;
        break;

        case 'J' :
        opcode_val += 0b1101111;
        break;

    }
    return opcode_val;
}

// fonction qui permet de coder les imm en binaire
uint32_t codage_immediate(char *imm) {

    // traduction de la chaine imm en sa valeur décimale
    int i = 0;
    int valeurD = 0;
    int neg = 0;
    if (imm[0] == '-') {
        neg = 1;
        i++;
    }
    while(imm[i] != '\0'){
        valeurD = valeurD * 10 + (imm[i] - '0');
        i++;
    }
    
    if (neg == 1) {
        valeurD = -valeurD;
    }
    return valeurD;
}