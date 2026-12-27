#ifndef CHIP8_H
#define CHIP8_H
#define CHIP8_DISPLAY_WIDTH 64
#define CHIP8_DISPLAY_HEIGHT 32

#include <stdint.h>
#include <stdbool.h>

typedef struct
{
    uint8_t memory[4096];
    uint8_t V[16];
    uint16_t I;
    uint16_t pc;
    uint8_t display[32][64];
} Chip8;

void init_chip8(Chip8 *cpu);
void step(Chip8 *cpu);
bool load_rom(Chip8 *cpu, const char *filename);

#endif