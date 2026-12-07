#ifndef RAM_H
#define RAM_H

#include <stdint.h>

#define RAM_SIZE 4096
#define ROM_START_ADDR 0x0200

struct Ram {
    uint8_t bytes[RAM_SIZE];
};

void Ram_init(struct Ram* ram);
int Read_Ram(const struct Ram* ram, int position, uint8_t* out_value);
int Write_Ram(struct Ram* ram, int position, uint8_t data);
int load_ROM(const char* file, struct Ram* ram);

#endif