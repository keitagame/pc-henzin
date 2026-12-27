#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "pce.h"

static uint8_t* load_rom(const char *path, size_t *out_size) {
    FILE *fp = fopen(path, "rb");
    if (!fp) {
        perror("fopen");
        return NULL;
    }

    
    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    if (file_size <= 0) {
        fprintf(stderr, "Error: empty or invalid file.\n");
        fclose(fp);
        return NULL;
    }

    
    size_t offset = 0;
    if ((file_size % 8192) == 512) {
        offset = 512;
        printf("Detected 512-byte ROM header. Skipping.\n");
    }

    size_t rom_size = (size_t)file_size - offset;
    uint8_t *buf = (uint8_t *)malloc(rom_size);
    if (!buf) {
        fprintf(stderr, "Error: out of memory.\n");
        fclose(fp);
        return NULL;
    }

    fseek(fp, (long)offset, SEEK_SET);
    size_t read_bytes = fread(buf, 1, rom_size, fp);
    fclose(fp);

    if (read_bytes != rom_size) {
        fprintf(stderr, "Error: failed to read ROM data.\n");
        free(buf);
        return NULL;
    }

    *out_size = rom_size;
    return buf;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <rom.pce>\n", argv[0]);
        return 1;
    }

    size_t rom_size = 0;
    uint8_t *rom = load_rom(argv[1], &rom_size);
    if (!rom) {
        return 1;
    }

    printf("Loaded ROM: %s (%zu bytes, %zu KB)\n", argv[1], rom_size, rom_size / 1024);

    static PCE pce;
    pce_init(&pce, rom, rom_size);
    pce_reset(&pce);

    
    printf("Reset PC: $%04X\n", pce.bus.cpu.pc);

    
    int steps = 20; 
    for (int i = 0; i < steps; i++) {
        CPU *c = &pce.bus.cpu;
        printf("[%03d] PC=$%04X A=$%02X X=$%02X Y=$%02X SP=$%02X P=$%02X\n",
               i, c->pc, c->a, c->x, c->y, c->sp, c->p);
        pce_step(&pce);
    }

    free(rom);
    printf("CUI frontend finished.\n");
    return 0;
}