
#include "bus.h"
#include <string.h>

void bus_init(Bus *bus, uint8_t *rom, size_t rom_size) {
    memset(bus, 0, sizeof(Bus));
    bus->rom = rom;
    bus->rom_size = rom_size;
}

void bus_reset(Bus *bus) {
    vdc_reset(&bus->vdc);
    vce_reset(&bus->vce);
    psg_reset(&bus->psg);
    cpu_reset(&bus->cpu, bus);
}

uint8_t bus_read(Bus *bus, uint16_t addr) {
    (void)bus;
    (void)addr;
    return 0;
}

void bus_write(Bus *bus, uint16_t addr, uint8_t val) {
    (void)bus;
    (void)addr;
    (void)val;
}

void bus_step(Bus *bus) {
    int cycles = cpu_step(&bus->cpu, bus);
    vdc_step(&bus->vdc, cycles);
    psg_step(&bus->psg, cycles);
}