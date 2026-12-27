
#ifndef CPU_H
#define CPU_H

#include <stdint.h>
#include <stdbool.h>

typedef struct Bus Bus; 

#define FLAG_C      0x01
#define FLAG_Z      0x02
#define FLAG_I      0x04
#define FLAG_D      0x08
#define FLAG_B      0x10
#define FLAG_T      0x20
#define FLAG_O      0x40
#define FLAG_N      0x80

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

void cpu_set_irq(CPU *cpu, bool state);
void cpu_trigger_nmi(CPU *cpu);

#endif 