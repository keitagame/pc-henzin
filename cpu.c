
#include "cpu.h"
#include "bus.h"
#include <string.h>

void cpu_reset(CPU *cpu, Bus *bus) {
    (void)bus;
    memset(cpu, 0, sizeof(CPU));
}

int cpu_step(CPU *cpu, Bus *bus) {
    (void)cpu;
    (void)bus;
    return 0;
}