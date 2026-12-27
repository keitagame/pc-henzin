//================================================
// CPU
//================================================
#include "cpu.h"
#include "bus.h"
#include <string.h>
//フラグ操作
static inline void set_flag(CPU *cpu, uint8_t flag, bool cond) {
    if (cond) cpu->p |= flag;
    else      cpu->p &= ~flag;
}
//うぷだてNZ、NZなんて言われるとNextZを思い出すZE☆

static inline void update_nz(CPU *cpu, uint8_t val) {
    set_flag(cpu, FLAG_Z, val == 0);
    set_flag(cpu, FLAG_N, (val & 0x80) != 0);
}
//ふぇっち8
static inline uint8_t fetch8(CPU *cpu, Bus *bus) {
    return bus_read(bus, cpu->pc++);
}
//ふぇっち16
static inline uint16_t fetch16(CPU *cpu, Bus *bus) {
    uint16_t lo = fetch8(cpu, bus);
    uint16_t hi = fetch8(cpu, bus);
    return (hi << 8) | lo;
}
static inline void push8(CPU *cpu, Bus *bus, uint8_t val) {
    //HuC6280のスタックは 0x2100 ページ固定っぽい
    bus_write(bus, 0x2100 | cpu->sp, val);
    cpu->sp--;
}
static inline uint8_t pop8(CPU *cpu, Bus *bus) {
    cpu->sp++;
    return bus_read(bus, 0x2100 | cpu->sp);
}
static inline uint16_t addr_zp(CPU *cpu, Bus *bus) {
    //HuC6280のゼロページは 0x2000 ページ固定 
    return 0x2000 | fetch8(cpu, bus);
}
void cpu_set_irq(CPU *cpu, bool state) {
    cpu->irq_pending = state;
}

void cpu_trigger_nmi(CPU *cpu) {
    cpu->nmi_pending = true;
}
void cpu_reset(CPU *cpu, Bus *bus) {
    memset(cpu, 0, sizeof(CPU));
    cpu->sp = 0xFD;
    cpu->p  = FLAG_I;
    
    for (int i = 0; i < 8; i++) {
        cpu->mpr[i] = 0x00;
    }
    memset(cpu, 0, sizeof(CPU));
    uint16_t lo = bus_read(bus, 0xFFFE);
    uint16_t hi = bus_read(bus, 0xFFFF);
    cpu->pc = (hi << 8) | lo;
}

int cpu_step(CPU *cpu, Bus *bus) {
    int cycles = 0;
    if (cpu->nmi_pending) {
        cpu->nmi_pending = false;
        push8(cpu, bus, (cpu->pc >> 8) & 0xFF);
        push8(cpu, bus, cpu->pc & 0xFF);
        push8(cpu, bus, cpu->p & ~FLAG_B);
        set_flag(cpu, FLAG_I, true);
        set_flag(cpu, FLAG_T, false);
        cpu->pc = bus_read(bus, 0xFFFC) | (bus_read(bus, 0xFFFD) << 8);
        cpu->cycles += 8;
        return 8;
    }
    //すまんが力尽きそうだ
    uint16_t op_pc = cpu->pc;
    uint8_t opcode = fetch8(cpu, bus);
    switch (opcode) {
        
        case 0xEA: cycles = 2; break; 
        case 0x78: set_flag(cpu, FLAG_I, true);  cycles = 2; break; 
        case 0x58: set_flag(cpu, FLAG_I, false); cycles = 2; break; 
        case 0xD8: set_flag(cpu, FLAG_D, false); cycles = 2; break; 
        case 0xF8: set_flag(cpu, FLAG_D, true);  cycles = 2; break;
        case 0x18: set_flag(cpu, FLAG_C, false); cycles = 2; break; 
        case 0x38: set_flag(cpu, FLAG_C, true);  cycles = 2; break; 
        case 0xD4: cycles = 3; break; 
        case 0x54: cycles = 3; break; 

        
        case 0xA9: cpu->a = fetch8(cpu, bus); update_nz(cpu, cpu->a); cycles = 2; break; 
        case 0xA2: cpu->x = fetch8(cpu, bus); update_nz(cpu, cpu->x); cycles = 2; break; 
        case 0xA0: cpu->y = fetch8(cpu, bus); update_nz(cpu, cpu->y); cycles = 2; break; 

        case 0x85: bus_write(bus, addr_zp(cpu, bus), cpu->a); cycles = 4; break; 
        case 0x86: bus_write(bus, addr_zp(cpu, bus), cpu->x); cycles = 4; break; 
        case 0x84: bus_write(bus, addr_zp(cpu, bus), cpu->y); cycles = 4; break; 
        case 0x64: bus_write(bus, addr_zp(cpu, bus), 0x00);   cycles = 4; break; 

        case 0x8D: bus_write(bus, fetch16(cpu, bus), cpu->a); cycles = 5; break; 
        case 0x9C: bus_write(bus, fetch16(cpu, bus), 0x00);   cycles = 5; break; 
        case 0x9A: cpu->sp = cpu->x; cycles = 2; break; 
        case 0xAA: cpu->x = cpu->a; update_nz(cpu, cpu->x); cycles = 2; break; 
        case 0x8A: cpu->a = cpu->x; update_nz(cpu, cpu->a); cycles = 2; break; 
        case 0xA8: cpu->y = cpu->a; update_nz(cpu, cpu->y); cycles = 2; break; 
        case 0x98: cpu->a = cpu->y; update_nz(cpu, cpu->a); cycles = 2; break; 

        
        case 0x4C: cpu->pc = fetch16(cpu, bus); cycles = 4; break; 
        case 0x20: { 
            uint16_t target = fetch16(cpu, bus);
            uint16_t ret = cpu->pc - 1;
            push8(cpu, bus, (ret >> 8) & 0xFF);
            push8(cpu, bus, ret & 0xFF);
            cpu->pc = target;
            cycles = 7;
            break;
        }
        case 0x60: { 
            uint16_t lo = pop8(cpu, bus);
            uint16_t hi = pop8(cpu, bus);
            cpu->pc = ((hi << 8) | lo) + 1;
            cycles = 7;
            break;
        }

        case 0x53: { 
            uint8_t mask = fetch8(cpu, bus);
            for (int i = 0; i < 8; i++) {
                if (mask & (1 << i)) cpu->mpr[i] = cpu->a;
            }
            cycles = 5;
            break;
        }
        case 0x43: { 
            uint8_t mask = fetch8(cpu, bus);
            for (int i = 0; i < 8; i++) {
                if (mask & (1 << i)) cpu->a = cpu->mpr[i];
            }
            cycles = 4;
            break;
        }
        case 0x03: bus_write(bus, 0x0000, fetch8(cpu, bus)); cycles = 4; break; 
        case 0x13: bus_write(bus, 0x0002, fetch8(cpu, bus)); cycles = 4; break; 
        case 0x23: bus_write(bus, 0x0003, fetch8(cpu, bus)); cycles = 4; break; 

        default:
            
            cycles = 2;
            break;
    }

    //まるで意味がわからんぞ
    if (opcode != 0xF4) {
        set_flag(cpu, FLAG_T, false);
    }

    cpu->cycles += cycles;
    return cycles;
    
}