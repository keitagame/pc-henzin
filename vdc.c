
#include "vdc.h"
#include <string.h>

void vdc_reset(VDC *vdc) {
    memset(vdc, 0, sizeof(VDC));
}

uint8_t vdc_read(VDC *vdc, uint16_t addr) {
    (void)vdc;
    (void)addr;
    return 0;
}

void vdc_write(VDC *vdc, uint16_t addr, uint8_t val) {
    (void)vdc;
    (void)addr;
    (void)val;
}

void vdc_step(VDC *vdc, int cycles) {
    (void)vdc;
    (void)cycles;
}