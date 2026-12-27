// pce.h
#ifndef PCE_H
#define PCE_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "bus.h"

#define PCE_MAX_WIDTH  512
#define PCE_MAX_HEIGHT 240

typedef struct {
    Bus      bus;
    uint32_t framebuffer[PCE_MAX_WIDTH * PCE_MAX_HEIGHT]; 
    int16_t  audio_buf[2048];
    size_t   audio_samples;
} PCE;

void pce_init(PCE *pce, uint8_t *rom, size_t rom_size);
void pce_reset(PCE *pce);

void pce_step(PCE *pce);
void pce_run_frame(PCE *pce);

const uint32_t* pce_get_framebuffer(const PCE *pce);
const int16_t*  pce_get_audio_buffer(const PCE *pce, size_t *out_samples);
void            pce_set_joypad(PCE *pce, int port, uint8_t state);

#endif