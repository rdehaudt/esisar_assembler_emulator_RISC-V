#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include "write_memory.h"
#include "execute_memory.h"


void init_memory(FILE *input_hex, int64_t *memory_emu) {

    int i = 0;
    int control_loop = 1;

    while(control_loop != -1 && i < 16384/8) {

        int64_t inst1,inst2,inst_conc = 0;
        control_loop = fscanf(input_hex,"%16lx",&inst1);
        
        if (control_loop == -1) {
            while (i < 16384/8) {
                memory_emu[i] = 0;
                i++;
            }
        }
        else {
            control_loop = fscanf(input_hex,"%16lx",&inst2);
            if (control_loop == -1) {
                inst2 = 0;
            }
            
            inst1 = inst1 << 32;
            inst_conc = inst1 | inst2;
            memory_emu[i] = inst_conc;

            if (control_loop == -1) {
                i++;
                while (i < 16384/8) {
                    memory_emu[i] = 0;
                    i++;
                }
            }
            i++;
        }
        
    }
    
    int pc = 0;
    while(memory_emu[pc] != 0) {
        pc++;
    }
}


void read_memory(int64_t *memory_emu, int64_t tab_registres[32][2], FILE *output_file) {

    tab_registres[2][0] = 16384/8 - 1; // sp prend l'indice de la dernière valeur de la mémoire
    int pc = 0; // ce PC correspond au PC de notre mémoire considérée comme un tableau par notre code C
    int pc_octets = 0; // ce PC correspond au vrai registre PC de l'assembleur qui compte en octets
    
    while (memory_emu[pc] != 0) {
        
        int64_t inst_conc = memory_emu[pc];
        int64_t inst1 = inst_conc >> 32;
        int64_t inst2 = (inst_conc << 32) >> 32;
        
        if (pc_octets == 0) {
           pc_octets = decode_hex(inst1,memory_emu,tab_registres,pc_octets);
        }
        
        else {
            if (pc_octets - (8*pc) == 0) { // on execute inst1 si cela est vrai
                pc_octets = decode_hex(inst1,memory_emu,tab_registres,pc_octets);
            }
            else { // cas ou on exécute inst2
                pc_octets = decode_hex(inst2,memory_emu,tab_registres,pc_octets);
            }
        }
        
        pc = floor(pc_octets / 8);
    }
    
    tab_registres[2][0] = 8*(tab_registres[2][0] + 1);
    tab_registres[2][1] = 1;
    tab_registres[0][1] = 0; // on n'affiche pas le registre zero car toujours égal à 0
    
    char *registre_name[32] = {"zero","ra","sp","gp","tp","t0","t1","t2","s0","s1","a0","a1","a2","a3","a4","a5","a6","a7","s2","s3","s4","s5","s6","s7","s8","s9","s10","s11","t3","t4","t5","t6"};
    
    for (int i = 0; i < 32;i++) {
        if(tab_registres[i][1]) { // Le registre à été modifié au cours de l'éxécution
            fprintf(output_file,"%s : %ld\n",registre_name[i],tab_registres[i][0]);
        }
    }
}