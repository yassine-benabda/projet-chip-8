#ifndef PROCESSOR_H
#define PROCESSOR_H

#include <stdint.h>
#include <stlib.h>
#include <../display/display.h>
#include <Ram.h>

struct Processor {
    uint8_t Vx[16];
    uint16_t I;
    uint16_t stack[16];
    uint8_t sp;
    uint8_t delay_timer;
    uint8_t sound_timer;
    uint16_t PC;
    struct Ram * ram;
    struct Display * display;
};

struct decoded_instruction {
    uint16_t n1;
    uint16_t n2;
    uint16_t n3;
    uint16_t n4;
    uint16_t nn;
    uint16_t nnn;
};
#endif