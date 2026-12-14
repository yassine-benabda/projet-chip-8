#include "Ram.h"
#include "../include/misc/debug.h"
#include <stdio.h>
#include <stdlib.h>

int main (){
    char *file = "rom/1-chip8-logo.ch8";
    struct  Ram *ram =  malloc(sizeof (struct Ram));
    load_ROM(file, ram);
    for (int i = 512; i < 4096; i+=2){ 
        uint16_t instruction = (Read_Ram(ram, i) << 8) | Read_Ram(ram, i + 1);
            const char *instruction_str = instruction_as_str(instruction);
            printf("Ligne %d de la ram = %d\n", i, instruction );
            printf("L'intruction correspondante est : %s\n", instruction_str);
    }
    free(ram);
}