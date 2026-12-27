
#ifndef BUS_H
#define BUS_H

#include <stdint.h>
#include <stddef.h>
#include "cpu.h"
#include "vdc.h"
#include "vce.h"
#include "psg.h"

typedef struct Bus {
    CPU      cpu;
    VDC      vdc;
    VCE      vce;
    PSG      psg;

    uint8_t  ram[0x2000]; 
    uint8_t *rom;         
    size_t   rom_size;
} Bus;

void    bus_init(Bus *bus, uint8_t *rom, size_t rom_size);
void    bus_reset(Bus *bus);
uint8_t bus_read(Bus *bus, uint16_t addr);
void    bus_write(Bus *bus, uint16_t addr, uint8_t val);
void    bus_step(Bus *bus);

#endif 
