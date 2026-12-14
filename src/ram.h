#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#ifndef RAM
#define RAM

struct Ram {
    uint8_t bytes[4096];
};

// read ram
int Read_Ram(struct Ram *ram,int position);

// write ram
int Write_Ram(struct Ram *ram, int position, uint8_t data );

// insert rom
int load_ROM(char * file, struct Ram *ram);

// (*) NULL if no such node exists
# endif