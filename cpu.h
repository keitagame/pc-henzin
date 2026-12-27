
#ifndef CPU_H
#define CPU_H

#include <stdint.h>
#include <stdbool.h>

typedef struct Bus Bus; 

typedef struct {
    uint8_t  a;
    uint8_t  x;
    uint8_t  y;
    uint8_t  sp;
    uint16_t pc;
    uint8_t  p;
    uint8_t  mpr[8];
    uint64_t cycles;
    bool     irq_pending;
    bool     nmi_pending;
} CPU;

void cpu_reset(CPU *cpu, Bus *bus);
int  cpu_step(CPU *cpu, Bus *bus);

#endif 