// psg.h
#ifndef PSG_H
#define PSG_H

#include <stdint.h>

typedef struct {
    uint8_t ch_select;
    uint8_t global_balance;
    uint8_t lfo_freq;
    uint8_t lfo_ctrl;
} PSG;

void    psg_reset(PSG *psg);
uint8_t psg_read(PSG *psg, uint16_t addr);
void    psg_write(PSG *psg, uint16_t addr, uint8_t val);
void    psg_step(PSG *psg, int cycles);

#endif 