#include <stdio.h>
#include <stdint.h>
#include "ram.h"

int main(void) {
    struct Ram ram;
    Ram_init(&ram);

    if (load_ROM("1-chip8-logo-2.ch8", &ram) != 0) {
        return 1;
    }

    for (uint16_t i = 0; i < 64; i += 2) {
        uint8_t b1 = 0, b2 = 0;
        if (Read_Ram(&ram, 0x0200 + i, &b1) != 0 ||
            Read_Ram(&ram, 0x0200 + i + 1, &b2) != 0) {
            break;
        }
        uint16_t opcode = ((uint16_t)b1 << 8) | b2;
        printf("0x%04X : 0x%04X\n", 0x0200 + i, opcode);
    }

    return 0;
}