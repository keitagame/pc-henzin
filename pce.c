// A PC Engine emulator by HENZIN, for HENZIN, and of HENZIN.
//  _    _ ______ _   _ ___________ _   _ 
// | |  | |  ____| \ | |___  /_   _| \ | |
// | |__| | |__  |  \| |  / /  | | |  \| |
// |  __  |  __| | . ` | / /   | | | . ` |
// | |  | | |____| |\  |/ /__ _| |_| |\  |
// |_|  |_|______|_| \_/_____|_____|_| \_|
//
// 一日目、まあだいたいの骨格を作っていく。クソコードであること以外は至って普通のpcエンジンエミュレータです。
// ちなみにこのファイルはエントリポイントじゃないよ
// pce.c
#include "pce.h"
#include <string.h>

void pce_init(PCE *pce, uint8_t *rom, size_t rom_size) {
    memset(pce, 0, sizeof(PCE));
    bus_init(&pce->bus, rom, rom_size);
}

void pce_reset(PCE *pce) {
    bus_reset(&pce->bus);
    memset(pce->framebuffer, 0, sizeof(pce->framebuffer));
    pce->audio_samples = 0;
}

void pce_step(PCE *pce) {
    bus_step(&pce->bus);
}

void pce_run_frame(PCE *pce) {
    
    bus_step(&pce->bus);
    pce->audio_samples = 0;
}

const uint32_t* pce_get_framebuffer(const PCE *pce) {
    return pce->framebuffer;
}

const int16_t* pce_get_audio_buffer(const PCE *pce, size_t *out_samples) {
    if (out_samples) *out_samples = pce->audio_samples;
    return pce->audio_buf;
}

void pce_set_joypad(PCE *pce, int port, uint8_t state) {
    (void)pce;
    (void)port;
    (void)state;
}