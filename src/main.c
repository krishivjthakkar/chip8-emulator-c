#include "chip8.h"
#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>

int main(int argc, char *argv[])
{

    const int scale = 10;
    const int width = CHIP8_DISPLAY_WIDTH * scale;
    const int height = CHIP8_DISPLAY_HEIGHT * scale;
    const char *title = "CHIP-8 EMULATOR";
    const int instructions_per_frame = 10;

    if(argc != 2) {
        fprintf(stderr, "Usage: %s <rom_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Chip8 cpu;
    init_chip8(&cpu);

    if (!load_rom(&cpu, argv[1])) {
        fprintf(stderr, "Failed to load ROM: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    InitWindow(width, height, title);  // Initialize window and OpenGL context

    SetTargetFPS(60);

    while(!WindowShouldClose()) {
        
        for(int i = 0; i < instructions_per_frame; i++) {
            step(&cpu);
        }

        BeginDrawing();

            ClearBackground(BLACK);

            for(int y = 0; y < CHIP8_DISPLAY_HEIGHT; y++) {
                for(int x = 0; x < CHIP8_DISPLAY_WIDTH; x++) {
                    if(cpu.display[y][x] == 1) {
                        DrawRectangle(scale * x, scale * y, scale, scale, WHITE);
                    }
                }
            }


        EndDrawing();
    }

    CloseWindow();

    return EXIT_SUCCESS;
}
