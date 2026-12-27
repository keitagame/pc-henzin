// psg.c
#include "psg.h"
#include <string.h>

void psg_reset(PSG *psg) {
    memset(psg, 0, sizeof(PSG));
}

uint8_t psg_read(PSG *psg, uint16_t addr) {
    (void)psg;
    (void)addr;
    return 0;
}

void psg_write(PSG *psg, uint16_t addr, uint8_t val) {
    (void)psg;
    (void)addr;
    (void)val;
}

void psg_step(PSG *psg, int cycles) {
    (void)psg;
    (void)cycles;
}