#include <stddef.h>
#include <stdint.h>

static inline uint8_t inb(uint16_t port) {
    uint8_t result;
    __asm__ volatile ("inb %1, %0" : "=a"(result) : "Nd"(port));
    return result;
}

static uint16_t * const VGA_MEMORY = (uint16_t*) 0xB8000;
static const size_t VGA_WIDTH = 80;
static const size_t VGA_HEIGHT = 25;
static size_t term_row = 0;
static size_t term_col = 0;
static const uint8_t term_color = 0x0F;

void term_clear(void) {
    for (size_t i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        VGA_MEMORY[i] = (uint16_t)' ' | (uint16_t)(term_color << 8);
    }
    term_row = 0;
    term_col = 0;
}

void term_putchar(char c) {
    if (c == '\n') {
        term_col = 0;
        term_row++;
    } else if (c == '\b') {
        if (term_col > 0) {
            term_col--;
            VGA_MEMORY[term_row * VGA_WIDTH + term_col] = (uint16_t)' ' | (uint16_t)(term_color << 8);
        }
    } else {
        VGA_MEMORY[term_row * VGA_WIDTH + term_col] = (uint16_t)c | (uint16_t)(term_color << 8);
        term_col++;
    }
    if (term_col >= VGA_WIDTH) { term_col = 0; term_row++; }
    if (term_row >= VGA_HEIGHT) { term_row = 0; }
}

void term_write(const char *str) {
    for (size_t i = 0; str[i] != '\0'; i++) term_putchar(str[i]);
}

static const char scancode_to_ascii[128] = {
    0, 27,'1','2','3','4','5','6','7','8','9','0','-','=','\b',
    '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',
    0,'a','s','d','f','g','h','j','k','l',';','\'','`',
    0,'\\','z','x','c','v','b','n','m',',','.','/', 0,
    '*', 0, ' '
};

char keyboard_read_char(void) {
    while ((inb(0x64) & 1) == 0) { }
    uint8_t scancode = inb(0x60);
    if (scancode & 0x80) return 0;
    if (scancode >= 128) return 0;
    return scancode_to_ascii[scancode];
}

void kernel_main(void) {
    term_clear();
    term_write("Hello from my own OS!\n");
    term_write("Type something:\n");

    while (1) {
        char c = keyboard_read_char();
        if (c != 0) term_putchar(c);
    }
}
