//vdc.h たしかvceが色でvdcが形を作る的なイメージだったけ
#ifndef VDC_H
#define VDC_H
#include <stdint.h>
typedef struct {
    uint8_t  ar;
    uint16_t regs[0x20];
    uint16_t vram[0x8000];
    uint8_t  status;
} VDC;
void    vdc_reset(VDC *vdc);
uint8_t vdc_read(VDC *vdc, uint16_t addr);
void    vdc_write(VDC *vdc, uint16_t addr, uint8_t val);
void    vdc_step(VDC *vdc, int cycles);
#endif