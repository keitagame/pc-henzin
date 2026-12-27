//pcエンジンはさ実は色は9bitでごわす
#ifndef VCE_H
#define VCE_H

#include <stdint.h>

typedef struct {
    uint16_t control;
    uint16_t cta;
    uint16_t palette[0x200];
} VCE;

void    vce_reset(VCE *vce);
uint8_t vce_read(VCE *vce, uint16_t addr);
void    vce_write(VCE *vce, uint16_t addr, uint8_t val);

#endif 