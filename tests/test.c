#include <stdio.h>
#include <assert.h>
#include "chip8.h"

void test_jump(void);
void test_register_load(void);
void test_addition(void);
void test_index_register(void);
void test_clear_screen(void);
void test_draw(void);
void test_collision(void);
void test_load_rom(void);
void test_missing_rom(void);
void test_oversized_rom(void);

int main(void) { 

    test_jump();
    test_register_load();
    test_addition();
    test_index_register();
    test_clear_screen();
    test_draw();
    test_collision();
    test_load_rom();
    test_missing_rom();
    test_oversized_rom();
    
    return 0;
}

void test_jump(void) {
    
    Chip8 cpu = {0};
    cpu.pc = 0x200;

    // A tiny program stored directly in memory
    cpu.memory[0x200] = 0x12;
    cpu.memory[0x201] = 0x06; // Jump to 0x206

    step(&cpu);

    assert(cpu.pc == 0x206);

    puts("Jump test passed!");


}

void test_register_load(void) {
    Chip8 cpu = {0};
    cpu.pc = 0x200;

    // A tiny program stored directly in memory
    cpu.memory[0x200] = 0x61;
    cpu.memory[0x201] = 0x0A; // V1 = 10

    step(&cpu);

    assert(cpu.V[1] == 10);
    assert(cpu.pc == 0x202);

    puts("Register load test passed!");
}

void test_addition(void) {
    Chip8 cpu = {0};
    cpu.pc = 0x200;

    // A tiny program stored directly in memory
    cpu.memory[0x200] = 0x61;
    cpu.memory[0x201] = 0x0A; // V1 = 10

    cpu.memory[0x202] = 0x71;
    cpu.memory[0x203] = 0x05; // V1 += 5


    step(&cpu);
    step(&cpu);

    assert(cpu.V[1] == 15);
    assert(cpu.pc == 0x204);

    puts("Addition test passed!");

}
void test_index_register(void) {
    Chip8 cpu = {0};
    cpu.pc = 0x200;

    // Continue tiny program to test the I register
    cpu.memory[0x200] = 0xA2;
    cpu.memory[0x201] = 0xF0; // I = 0x2F0

    step(&cpu);

    assert(cpu.I == 0x2F0);
    assert(cpu.pc == 0x202);

    puts("I register test passed!");

}
void test_clear_screen(void) {
    Chip8 cpu = {0};
    cpu.pc = 0x200;

    // Clear screen test
    cpu.display[0][0] = 1;

    cpu.memory[0x200] = 0x00;
    cpu.memory[0x201] = 0xE0;

    step(&cpu);

    assert(cpu.display[0][0] == 0);
    assert(cpu.pc == 0x202);

    puts("Clear-screen test passed!");
}
void test_draw(void) {
    Chip8 cpu = {0};
    cpu.pc = 0x200;

    // Drawing test
    cpu.I = 0x300;
    cpu.memory[0x300] = 0xF0; // 11110000

    cpu.V[1] = 10;
    cpu.V[2] = 20;

    cpu.memory[0x200] = 0xD1;
    cpu.memory[0x201] = 0x21;

    step(&cpu);

    assert(cpu.display[20][10] == 1);
    assert(cpu.display[20][11] == 1);
    assert(cpu.display[20][12] == 1);
    assert(cpu.display[20][13] == 1);
    assert(cpu.display[20][14] == 0);
    assert(cpu.V[15] == 0);
    assert(cpu.pc == 0x202);

    puts("Drawing test passed!");


}
void test_collision(void) {
    Chip8 cpu = {0};
    cpu.pc = 0x200;

    // Drawing test
    cpu.I = 0x300;
    cpu.memory[0x300] = 0xF0; // 11110000

    cpu.V[1] = 10;
    cpu.V[2] = 20;

    cpu.display[20][10] = 1;

    cpu.memory[0x200] = 0xD1;
    cpu.memory[0x201] = 0x21;

    step(&cpu);

    assert(cpu.display[20][10] == 0);
    assert(cpu.display[20][11] == 1);
    assert(cpu.display[20][12] == 1);
    assert(cpu.display[20][13] == 1);
    assert(cpu.V[15] == 1);
    assert(cpu.pc == 0x202);

    puts("Collision test passed!");

}

void test_load_rom(void) {
    Chip8 cpu = {0};
    cpu.pc = 0x200;

    bool loaded = load_rom(&cpu, "test.ch8");
    assert(loaded);

    assert(cpu.memory[0x200] == 0x61);
    assert(cpu.memory[0x201] == 0x0A);
    assert(cpu.memory[0x202] == 0x71);
    assert(cpu.memory[0x203] == 0x05);

    step(&cpu);
    step(&cpu);

    assert(cpu.V[1] == 15);
    assert(cpu.pc == 0x204);

    puts("ROM loading test passed!");
}

void test_missing_rom(void) {
    Chip8 cpu = {0};
    cpu.pc = 0x200;

    bool loaded = load_rom(&cpu, "nonexistent.ch8");
    assert(!loaded);
    puts("Missing ROM loading test passed!");
}

void test_oversized_rom(void) {
    Chip8 cpu = {0};
    cpu.pc = 0x200;

    bool loaded = load_rom(&cpu, "oversized.ch8");
    assert(!loaded);

    puts("Oversized ROM loading test passed!");
}