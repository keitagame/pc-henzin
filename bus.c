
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
static inline uint8_t get_bank(Bus *bus, uint16_t addr) {
    return bus->cpu.mpr[addr >> 13];
}
uint8_t bus_read(Bus *bus, uint16_t addr) {
    uint8_t  bank   = get_bank(bus, addr);
    uint16_t offset = addr & 0x1FFF;

    if (bank < 0x80) {
        if (!bus->rom || bus->rom_size == 0) return 0xFF;
        size_t phys = ((size_t)bank << 13) | offset;
        return bus->rom[phys % bus->rom_size];
    }

    if (bank >= 0xF8 && bank <= 0xFB) {
        return bus->ram[offset];
    }

    if (bank == 0xFF) {
        switch (offset & 0x1C00) {
            case 0x0000: return vdc_read(&bus->vdc, offset & 0x0003);
            case 0x0400: return vce_read(&bus->vce, offset & 0x0007);
            case 0x0800: return psg_read(&bus->psg, offset & 0x000F);
            case 0x0C00: return 0x00;
            case 0x1000: return 0xFF;
            case 0x1400: return 0x00;
            default:     return 0xFF;
        }
    }

    
    return 0xFF;
}

void bus_write(Bus *bus, uint16_t addr, uint8_t val) {
    uint8_t  bank   = get_bank(bus, addr);
    uint16_t offset = addr & 0x1FFF;

    if (bank >= 0xF8 && bank <= 0xFB) {
        bus->ram[offset] = val;
        return;
    }

    
    if (bank == 0xFF) {
        switch (offset & 0x1C00) {
            case 0x0000: vdc_write(&bus->vdc, offset & 0x0003, val); break;
            case 0x0400: vce_write(&bus->vce, offset & 0x0007, val); break;
            case 0x0800: psg_write(&bus->psg, offset & 0x000F, val); break;
            case 0x0C00: break;
            case 0x1000: break;
            case 0x1400: break;
            default: break;
        }
        return;
    }

    
}

void bus_step(Bus *bus) {
    int cycles = cpu_step(&bus->cpu, bus);
    vdc_step(&bus->vdc, cycles);
    psg_step(&bus->psg, cycles);
}