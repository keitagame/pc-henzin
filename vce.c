// vce.c
#include "vce.h"
#include <string.h>

void vce_reset(VCE *vce) {
    memset(vce, 0, sizeof(VCE));
}

uint8_t vce_read(VCE *vce, uint16_t addr) {
    (void)vce;
    (void)addr;
    return 0;
}

void vce_write(VCE *vce, uint16_t addr, uint8_t val) {
    (void)vce;
    (void)addr;
    (void)val;
}