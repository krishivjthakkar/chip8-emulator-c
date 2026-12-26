#ifndef CHIP8_H
#define CHIP8_H

#include <stdint.h>

typedef struct
{
    uint8_t memory[4096];
    uint8_t V[16];
    uint16_t I;
    uint16_t pc;
    uint8_t display[32][64];
} Chip8;

void step(Chip8 *cpu);

#endif