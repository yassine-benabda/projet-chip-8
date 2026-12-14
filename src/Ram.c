#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "Ram.h"

int Read_Ram(struct Ram *ram,int position) {
    if (position >= 4096 || position < 0) {
        return -1;
    }
    else {
        return ram->bytes[position];
    }
}

int Write_Ram(struct Ram *ram, int position, uint8_t data ) {
    if (position >= 4096 || position < 0) {
        return -1;
    }
    else {
        ram->bytes[position] = data;
        return 0;
    }
}

int load_ROM(char * file, struct Ram *ram){
    // File pointer to store the 
    // value returned by fopen
    FILE* fptr;
    uint8_t line;

    // Opening the file in read mode
    fptr = fopen(file, "rb");

    // checking if the file is 
    // opened successfully
    if (fptr == NULL) {
        printf("The file is not opened.");
        return 1;
    }
    else {
        int result = fread(&line, sizeof(uint8_t), 1, fptr);
        int compteur = 512; 
        while (result && compteur < 4096){
            Write_Ram(ram, compteur, line);
            result = fread(&line, sizeof(uint8_t), 1, fptr);
            compteur++;
        }
        fclose(fptr);
        return 0;

    }
}