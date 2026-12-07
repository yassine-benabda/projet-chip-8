#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "ram.h"

void Ram_init(struct Ram* ram) {
    if (ram != NULL) {
        memset(ram->bytes, 0, sizeof(ram->bytes));
    }
}

int Read_Ram(const struct Ram* ram, int position, uint8_t* out_value) {
    if (ram == NULL || out_value == NULL) {
        return -1;
    }
    if (position < 0 || position >= RAM_SIZE) {
        return -1;
    }
    *out_value = ram->bytes[position];
    return 0;
}

int Write_Ram(struct Ram* ram, int position, uint8_t data) {
    if (ram == NULL) {
        return -1;
    }
    if (position < 0 || position >= RAM_SIZE) {
        return -1;
    }
    ram->bytes[position] = data;
    return 0;
}

int load_ROM(const char* file, struct Ram* ram) {
    if (file == NULL || ram == NULL) {
        return -1;
    }

    FILE* fptr = fopen(file, "rb");
    if (fptr == NULL) {
        printf("The file is not opened.\n");
    }

    uint8_t line;
    int compteur = 0;

    while (fread(&line, sizeof(uint8_t), 1, fptr) == 1) {
        if (Write_Ram(ram, ROM_START_ADDR + compteur, line) != 0) {
            fclose(fptr);
            return -1;
        }
        compteur++;
    }

    fclose(fptr);
    return 0;
}