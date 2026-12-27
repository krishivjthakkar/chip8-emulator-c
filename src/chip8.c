#include "chip8.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <stdbool.h>

void init_chip8(Chip8 *cpu) {
    *cpu = (Chip8){0};
    cpu->pc = 0x200;
}

void step(Chip8 *cpu)
{
    assert(cpu->pc <= 4094);

    // FETCH: Read two bytes as one instruction
    uint16_t opcode = ((uint16_t)cpu->memory[cpu->pc] << 8) | cpu->memory[cpu->pc + 1];

    cpu->pc += 2;

    // DECODE: Extract parts of the instruction
    uint8_t x = (opcode >> 8) & 0x0F;
    uint8_t y = (opcode >> 4) & 0x0F;
    uint8_t n = opcode & 0x0F;
    uint8_t nn = opcode & 0xFF;
    uint16_t nnn = opcode & 0x0FFF;

    // EXECUTE
    switch (opcode & 0xF000)
    {
    case 0x0000:
        if (opcode == 0x00E0)
        { // Clear the display
            memset(cpu->display, 0, sizeof(cpu->display));
        }
        else
        {
            fprintf(stderr, "Unsupported opcode: %04X\n", (unsigned)opcode);
            exit(1);
        }
        break;

    case 0x1000: // Jump to address NNN
        cpu->pc = opcode & 0x0FFF;
        break;

    case 0x6000: // Set VX = NN
        cpu->V[x] = nn;
        break;

    case 0x7000: // Add NN to VX
        cpu->V[x] += nn;
        break;

    case 0xA000: // Set I = NNN
        cpu->I = nnn;
        break;

    case 0xD000:
    {
        uint8_t start_x = cpu->V[x] % 64; // Wrap around if necessary
        uint8_t start_y = cpu->V[y] % 32; // Wrap around
        cpu->V[15] = 0;                   // Reset VF
        for (int row = 0; row < n; row++)
        {
            uint8_t screen_y = start_y + row;
            if (screen_y >= 32)
            {
                break;
            }
            if ((cpu->I + row) >= 4096)
            {
                break;
            }
            uint8_t sprite_byte = cpu->memory[cpu->I + row];
            for (int col = 0; col < 8; col++)
            {
                uint8_t screen_x = start_x + col;

                if (screen_x >= 64)
                {
                    break;
                }

                if (((sprite_byte >> (7 - col)) & 1) == 1)
                {
                    if (cpu->display[screen_y][screen_x] == 1)
                    {
                        cpu->display[screen_y][screen_x] = 0;
                        cpu->V[15] = 1;
                    }
                    else
                    {
                        cpu->display[screen_y][screen_x] = 1;
                    }
                }
            }
        }
        break;
    }

    default:
        fprintf(stderr, "Unknown opcode: 0x%04X\n", (unsigned)opcode);
        exit(1);
    }
}

bool load_rom(Chip8 *cpu, const char *filename) {

    FILE *rom = fopen(filename, "rb");
    if (!rom) return false;

    if (fseek(rom, 0, SEEK_END) != 0) {
        fclose(rom);
        return false;
    }
    long size = ftell(rom);

    if (size < 0 || (size_t)size > sizeof(cpu->memory) - 0x200) {
        fclose(rom);
        return false;
    }


    if (fseek(rom, 0, SEEK_SET) != 0) {
        fclose(rom);
        return false;
    }

    size_t bytes_read = fread(&cpu->memory[0x200], 1, (size_t)size, rom);

    if (fclose(rom) == EOF) return false;

    return bytes_read == (size_t)size;
}