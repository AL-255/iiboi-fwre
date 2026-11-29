#include "cpu_6809.h"
#include "emu_common.h"
#include <string.h>

/* ============================================================================
 * Motorola MC6809 CPU Core Implementation
 * ============================================================================ */

static inline uint8_t rd8(m6809_cpu_t *cpu, uint16_t addr) {
    return cpu->mem_read8 ? cpu->mem_read8(cpu->bus_ctx, addr) : 0xFFu;
}

static inline void wr8(m6809_cpu_t *cpu, uint16_t addr, uint8_t val) {
    if (cpu->mem_write8) {
        cpu->mem_write8(cpu->bus_ctx, addr, val);
    }
}

static inline uint16_t rd16(m6809_cpu_t *cpu, uint16_t addr) {
    uint16_t hi = rd8(cpu, addr);
    uint16_t lo = rd8(cpu, (uint16_t)(addr + 1u));
    return (uint16_t)((hi << 8) | lo);
}

static inline void wr16(m6809_cpu_t *cpu, uint16_t addr, uint16_t val) {
    wr8(cpu, addr, (uint8_t)(val >> 8));
    wr8(cpu, (uint16_t)(addr + 1u), (uint8_t)val);
}

static inline uint8_t fetch8(m6809_cpu_t *cpu) {
    uint8_t v = rd8(cpu, cpu->pc);
    cpu->pc = (uint16_t)(cpu->pc + 1u);
    return v;
}

static inline uint16_t fetch16(m6809_cpu_t *cpu) {
    uint16_t hi = fetch8(cpu);
    uint16_t lo = fetch8(cpu);
    return (uint16_t)((hi << 8) | lo);
}

static inline uint16_t get_d(const m6809_cpu_t *cpu) {
    return (uint16_t)(((uint16_t)cpu->a << 8) | cpu->b);
}

static inline void set_d(m6809_cpu_t *cpu, uint16_t v) {
    cpu->a = (uint8_t)(v >> 8);
    cpu->b = (uint8_t)v;
}

static inline void set_s(m6809_cpu_t *cpu, uint16_t v) {
    cpu->s = v;
    cpu->nmi_armed = true;
}

/* Stack helpers (big-endian: LSB pushed first, MSB at lower address) */
static inline void push_s8(m6809_cpu_t *cpu, uint8_t v) {
    cpu->s = (uint16_t)(cpu->s - 1u);
    wr8(cpu, cpu->s, v);
}

static inline void push_s16(m6809_cpu_t *cpu, uint16_t v) {
    push_s8(cpu, (uint8_t)v);
    push_s8(cpu, (uint8_t)(v >> 8));
}

static inline uint8_t pull_s8(m6809_cpu_t *cpu) {
    uint8_t v = rd8(cpu, cpu->s);
    cpu->s = (uint16_t)(cpu->s + 1u);
    return v;
}

static inline uint16_t pull_s16(m6809_cpu_t *cpu) {
    uint16_t hi = pull_s8(cpu);
    uint16_t lo = pull_s8(cpu);
    return (uint16_t)((hi << 8) | lo);
}

static inline void push_u8(m6809_cpu_t *cpu, uint8_t v) {
    cpu->u = (uint16_t)(cpu->u - 1u);
    wr8(cpu, cpu->u, v);
}

static inline void push_u16(m6809_cpu_t *cpu, uint16_t v) {
    push_u8(cpu, (uint8_t)v);
    push_u8(cpu, (uint8_t)(v >> 8));
}

static inline uint8_t pull_u8(m6809_cpu_t *cpu) {
    uint8_t v = rd8(cpu, cpu->u);
    cpu->u = (uint16_t)(cpu->u + 1u);
    return v;
}

static inline uint16_t pull_u16(m6809_cpu_t *cpu) {
    uint16_t hi = pull_u8(cpu);
    uint16_t lo = pull_u8(cpu);
    return (uint16_t)((hi << 8) | lo);
}

static void push_entire_s(m6809_cpu_t *cpu) {
    push_s16(cpu, cpu->pc);
    push_s16(cpu, cpu->u);
    push_s16(cpu, cpu->y);
    push_s16(cpu, cpu->x);
    push_s8(cpu, cpu->dp);
    push_s8(cpu, cpu->b);
    push_s8(cpu, cpu->a);
    push_s8(cpu, cpu->cc);
}

/* Condition code flag helpers */
static inline void set_nz8(m6809_cpu_t *cpu, uint8_t v) {
    cpu->cc &= (uint8_t)~(M6809_CC_N | M6809_CC_Z);
    if (v & 0x80u) cpu->cc |= M6809_CC_N;
    if (v == 0u)   cpu->cc |= M6809_CC_Z;
}

static inline void set_nz16(m6809_cpu_t *cpu, uint16_t v) {
    cpu->cc &= (uint8_t)~(M6809_CC_N | M6809_CC_Z);
    if (v & 0x8000u) cpu->cc |= M6809_CC_N;
    if (v == 0u)     cpu->cc |= M6809_CC_Z;
}

static inline void set_nzv0_8(m6809_cpu_t *cpu, uint8_t v) {
    cpu->cc &= (uint8_t)~(M6809_CC_N | M6809_CC_Z | M6809_CC_V);
    if (v & 0x80u) cpu->cc |= M6809_CC_N;
    if (v == 0u)   cpu->cc |= M6809_CC_Z;
}

static inline void set_nzv0_16(m6809_cpu_t *cpu, uint16_t v) {
    cpu->cc &= (uint8_t)~(M6809_CC_N | M6809_CC_Z | M6809_CC_V);
    if (v & 0x8000u) cpu->cc |= M6809_CC_N;
    if (v == 0u)     cpu->cc |= M6809_CC_Z;
}

/* ALU helpers */
static uint8_t alu_add8(m6809_cpu_t *cpu, uint8_t a, uint8_t b, uint8_t c_in) {
    uint16_t r = (uint16_t)a + (uint16_t)b + (uint16_t)c_in;
    uint8_t res = (uint8_t)r;
    cpu->cc &= (uint8_t)~(M6809_CC_H | M6809_CC_N | M6809_CC_Z | M6809_CC_V | M6809_CC_C);
    if ((a ^ b ^ res) & 0x10u)             cpu->cc |= M6809_CC_H;
    if (res & 0x80u)                       cpu->cc |= M6809_CC_N;
    if (res == 0u)                         cpu->cc |= M6809_CC_Z;
    if (((a ^ res) & (b ^ res)) & 0x80u)   cpu->cc |= M6809_CC_V;
    if (r & 0x100u)                        cpu->cc |= M6809_CC_C;
    return res;
}

static uint8_t alu_sub8(m6809_cpu_t *cpu, uint8_t a, uint8_t b, uint8_t c_in) {
    uint16_t r = (uint16_t)a - (uint16_t)b - (uint16_t)c_in;
    uint8_t res = (uint8_t)r;
    cpu->cc &= (uint8_t)~(M6809_CC_N | M6809_CC_Z | M6809_CC_V | M6809_CC_C);
    if (res & 0x80u)                       cpu->cc |= M6809_CC_N;
    if (res == 0u)                         cpu->cc |= M6809_CC_Z;
    if (((a ^ b) & (a ^ res)) & 0x80u)     cpu->cc |= M6809_CC_V;
    if (r & 0x100u)                        cpu->cc |= M6809_CC_C;
    return res;
}

static uint16_t alu_add16(m6809_cpu_t *cpu, uint16_t a, uint16_t b) {
    uint32_t r = (uint32_t)a + (uint32_t)b;
    uint16_t res = (uint16_t)r;
    cpu->cc &= (uint8_t)~(M6809_CC_N | M6809_CC_Z | M6809_CC_V | M6809_CC_C);
    if (res & 0x8000u)                       cpu->cc |= M6809_CC_N;
    if (res == 0u)                           cpu->cc |= M6809_CC_Z;
    if (((a ^ res) & (b ^ res)) & 0x8000u)   cpu->cc |= M6809_CC_V;
    if (r & 0x10000u)                        cpu->cc |= M6809_CC_C;
    return res;
}

static uint16_t alu_sub16(m6809_cpu_t *cpu, uint16_t a, uint16_t b) {
    uint32_t r = (uint32_t)a - (uint32_t)b;
    uint16_t res = (uint16_t)r;
    cpu->cc &= (uint8_t)~(M6809_CC_N | M6809_CC_Z | M6809_CC_V | M6809_CC_C);
    if (res & 0x8000u)                       cpu->cc |= M6809_CC_N;
    if (res == 0u)                           cpu->cc |= M6809_CC_Z;
    if (((a ^ b) & (a ^ res)) & 0x8000u)     cpu->cc |= M6809_CC_V;
    if (r & 0x10000u)                        cpu->cc |= M6809_CC_C;
    return res;
}

static uint8_t alu_neg8(m6809_cpu_t *cpu, uint8_t v) {
    uint8_t res = (uint8_t)(0u - v);
    cpu->cc &= (uint8_t)~(M6809_CC_N | M6809_CC_Z | M6809_CC_V | M6809_CC_C);
    if (res & 0x80u) cpu->cc |= M6809_CC_N;
    if (res == 0u)   cpu->cc |= M6809_CC_Z;
    if (v == 0x80u)  cpu->cc |= M6809_CC_V;
    if (v != 0u)     cpu->cc |= M6809_CC_C;
    return res;
}

static uint8_t alu_com8(m6809_cpu_t *cpu, uint8_t v) {
    uint8_t res = (uint8_t)(~v);
    set_nzv0_8(cpu, res);
    cpu->cc |= M6809_CC_C;
    return res;
}

static uint8_t alu_lsr8(m6809_cpu_t *cpu, uint8_t v) {
    uint8_t res = (uint8_t)(v >> 1);
    cpu->cc &= (uint8_t)~(M6809_CC_N | M6809_CC_Z | M6809_CC_C);
    if (v & 0x01u) cpu->cc |= M6809_CC_C;
    if (res == 0u) cpu->cc |= M6809_CC_Z;
    return res;
}

static uint8_t alu_ror8(m6809_cpu_t *cpu, uint8_t v) {
    uint8_t old_c = (cpu->cc & M6809_CC_C) ? 0x80u : 0x00u;
    uint8_t res = (uint8_t)((v >> 1) | old_c);
    cpu->cc &= (uint8_t)~(M6809_CC_N | M6809_CC_Z | M6809_CC_C);
    if (v & 0x01u)   cpu->cc |= M6809_CC_C;
    if (res & 0x80u) cpu->cc |= M6809_CC_N;
    if (res == 0u)   cpu->cc |= M6809_CC_Z;
    return res;
}

static uint8_t alu_asr8(m6809_cpu_t *cpu, uint8_t v) {
    uint8_t res = (uint8_t)((v >> 1) | (v & 0x80u));
    cpu->cc &= (uint8_t)~(M6809_CC_N | M6809_CC_Z | M6809_CC_C);
    if (v & 0x01u)   cpu->cc |= M6809_CC_C;
    if (res & 0x80u) cpu->cc |= M6809_CC_N;
    if (res == 0u)   cpu->cc |= M6809_CC_Z;
    return res;
}

static uint8_t alu_asl8(m6809_cpu_t *cpu, uint8_t v) {
    uint8_t res = (uint8_t)(v << 1);
    cpu->cc &= (uint8_t)~(M6809_CC_N | M6809_CC_Z | M6809_CC_V | M6809_CC_C);
    if (v & 0x80u)         cpu->cc |= M6809_CC_C;
    if ((v ^ res) & 0x80u) cpu->cc |= M6809_CC_V;
    if (res & 0x80u)       cpu->cc |= M6809_CC_N;
    if (res == 0u)         cpu->cc |= M6809_CC_Z;
    return res;
}

static uint8_t alu_rol8(m6809_cpu_t *cpu, uint8_t v) {
    uint8_t old_c = (cpu->cc & M6809_CC_C) ? 0x01u : 0x00u;
    uint8_t res = (uint8_t)((v << 1) | old_c);
    cpu->cc &= (uint8_t)~(M6809_CC_N | M6809_CC_Z | M6809_CC_V | M6809_CC_C);
    if (v & 0x80u)         cpu->cc |= M6809_CC_C;
    if ((v ^ res) & 0x80u) cpu->cc |= M6809_CC_V;
    if (res & 0x80u)       cpu->cc |= M6809_CC_N;
    if (res == 0u)         cpu->cc |= M6809_CC_Z;
    return res;
}

static uint8_t alu_dec8(m6809_cpu_t *cpu, uint8_t v) {
    uint8_t res = (uint8_t)(v - 1u);
    cpu->cc &= (uint8_t)~(M6809_CC_N | M6809_CC_Z | M6809_CC_V);
    if (res & 0x80u) cpu->cc |= M6809_CC_N;
    if (res == 0u)   cpu->cc |= M6809_CC_Z;
    if (v == 0x80u)  cpu->cc |= M6809_CC_V;
    return res;
}

static uint8_t alu_inc8(m6809_cpu_t *cpu, uint8_t v) {
    uint8_t res = (uint8_t)(v + 1u);
    cpu->cc &= (uint8_t)~(M6809_CC_N | M6809_CC_Z | M6809_CC_V);
    if (res & 0x80u) cpu->cc |= M6809_CC_N;
    if (res == 0u)   cpu->cc |= M6809_CC_Z;
    if (v == 0x7Fu)  cpu->cc |= M6809_CC_V;
    return res;
}

static void alu_daa(m6809_cpu_t *cpu) {
    uint8_t a = cpu->a;
    uint8_t msn = a & 0xF0u;
    uint8_t lsn = a & 0x0Fu;
    uint8_t cf = 0u;
    if (lsn > 0x09u || (cpu->cc & M6809_CC_H)) {
        cf |= 0x06u;
    }
    if (msn > 0x80u && lsn > 0x09u) {
        cf |= 0x60u;
    }
    if (msn > 0x90u || (cpu->cc & M6809_CC_C)) {
        cf |= 0x60u;
    }
    uint16_t r = (uint16_t)a + (uint16_t)cf;
    cpu->a = (uint8_t)r;
    set_nz8(cpu, cpu->a);
    if (r & 0x100u) {
        cpu->cc |= M6809_CC_C;
    }
}

/* Addressing mode helpers */
static inline uint16_t ea_direct(m6809_cpu_t *cpu) {
    return (uint16_t)(((uint16_t)cpu->dp << 8) | fetch8(cpu));
}

static inline uint16_t ea_extended(m6809_cpu_t *cpu) {
    return fetch16(cpu);
}

static uint16_t *idx_reg_ptr(m6809_cpu_t *cpu, uint8_t rr) {
    switch (rr & 3u) {
        case 0: return &cpu->x;
        case 1: return &cpu->y;
        case 2: return &cpu->u;
        default: return &cpu->s;
    }
}

static uint16_t ea_indexed(m6809_cpu_t *cpu, int *extra_cycles) {
    uint8_t pb = fetch8(cpu);
    uint8_t rr = (pb >> 5) & 3u;
    uint16_t *reg = idx_reg_ptr(cpu, rr);
    uint16_t ea = 0;
    int extra = 0;

    if ((pb & 0x80u) == 0u) {
        /* 5-bit signed offset (-16..+15) */
        int8_t off = (pb & 0x10u) ? (int8_t)(pb | 0xE0u) : (int8_t)(pb & 0x0Fu);
        ea = (uint16_t)(*reg + (int16_t)off);
        extra = 1;
    } else {
        bool indirect = (pb & 0x10u) != 0u;
        switch (pb & 0x0Fu) {
            case 0x00: /* ,R+ */
                ea = *reg;
                *reg = (uint16_t)(*reg + 1u);
                if (rr == 3u) cpu->nmi_armed = true;
                extra = 2;
                break;
            case 0x01: /* ,R++ */
                ea = *reg;
                *reg = (uint16_t)(*reg + 2u);
                if (rr == 3u) cpu->nmi_armed = true;
                extra = 3;
                break;
            case 0x02: /* ,-R */
                *reg = (uint16_t)(*reg - 1u);
                if (rr == 3u) cpu->nmi_armed = true;
                ea = *reg;
                extra = 2;
                break;
            case 0x03: /* ,--R */
                *reg = (uint16_t)(*reg - 2u);
                if (rr == 3u) cpu->nmi_armed = true;
                ea = *reg;
                extra = 3;
                break;
            case 0x04: /* ,R */
                ea = *reg;
                extra = 0;
                break;
            case 0x05: /* B,R (signed) */
                ea = (uint16_t)(*reg + (int16_t)(int8_t)cpu->b);
                extra = 1;
                break;
            case 0x06: /* A,R (signed) */
                ea = (uint16_t)(*reg + (int16_t)(int8_t)cpu->a);
                extra = 1;
                break;
            case 0x08: /* n8,R (signed) */
                ea = (uint16_t)(*reg + (int16_t)(int8_t)fetch8(cpu));
                extra = 1;
                break;
            case 0x09: /* n16,R */
                ea = (uint16_t)(*reg + fetch16(cpu));
                extra = 4;
                break;
            case 0x0B: /* D,R */
                ea = (uint16_t)(*reg + get_d(cpu));
                extra = 4;
                break;
            case 0x0C: /* n8,PCR */
            {
                int8_t off = (int8_t)fetch8(cpu);
                ea = (uint16_t)(cpu->pc + (int16_t)off);
                extra = 1;
                break;
            }
            case 0x0D: /* n16,PCR */
            {
                uint16_t off = fetch16(cpu);
                ea = (uint16_t)(cpu->pc + off);
                extra = 5;
                break;
            }
            case 0x0F: /* [n16] extended indirect */
                ea = fetch16(cpu);
                extra = 2;
                break;
            default:
                cpu->undef_op_count++;
                ea = *reg;
                extra = 0;
                break;
        }
        if (indirect) {
            ea = rd16(cpu, ea);
            extra += 3;
        }
    }

    *extra_cycles = extra;
    return ea;
}

/* Branch condition evaluation */
static bool branch_cond(const m6809_cpu_t *cpu, uint8_t cc_op) {
    bool c = (cpu->cc & M6809_CC_C) != 0;
    bool v = (cpu->cc & M6809_CC_V) != 0;
    bool z = (cpu->cc & M6809_CC_Z) != 0;
    bool n = (cpu->cc & M6809_CC_N) != 0;
    switch (cc_op & 0x0Fu) {
        case 0x0: return true;              /* BRA */
        case 0x1: return false;             /* BRN */
        case 0x2: return !(c || z);         /* BHI */
        case 0x3: return (c || z);          /* BLS */
        case 0x4: return !c;                /* BCC / BHS */
        case 0x5: return c;                 /* BCS / BLO */
        case 0x6: return !z;                /* BNE */
        case 0x7: return z;                 /* BEQ */
        case 0x8: return !v;                /* BVC */
        case 0x9: return v;                 /* BVS */
        case 0xA: return !n;                /* BPL */
        case 0xB: return n;                 /* BMI */
        case 0xC: return (n == v);          /* BGE */
        case 0xD: return (n != v);          /* BLT */
        case 0xE: return !z && (n == v);    /* BGT */
        case 0xF: return z || (n != v);     /* BLE */
        default:  return false;
    }
}

/* TFR / EXG register access */
static uint16_t tfr_get_reg(const m6809_cpu_t *cpu, uint8_t code) {
    switch (code) {
        case 0x0: return get_d(cpu);
        case 0x1: return cpu->x;
        case 0x2: return cpu->y;
        case 0x3: return cpu->u;
        case 0x4: return cpu->s;
        case 0x5: return cpu->pc;
        case 0x8: return (uint16_t)(0xFF00u | cpu->a);
        case 0x9: return (uint16_t)(0xFF00u | cpu->b);
        case 0xA: return (uint16_t)(0xFF00u | cpu->cc);
        case 0xB: return (uint16_t)(0xFF00u | cpu->dp);
        default:  return 0xFFFFu;
    }
}

static void tfr_set_reg(m6809_cpu_t *cpu, uint8_t code, uint16_t val) {
    switch (code) {
        case 0x0: set_d(cpu, val); break;
        case 0x1: cpu->x = val; break;
        case 0x2: cpu->y = val; break;
        case 0x3: cpu->u = val; break;
        case 0x4: set_s(cpu, val); break;
        case 0x5: cpu->pc = val; break;
        case 0x8: cpu->a = (uint8_t)val; break;
        case 0x9: cpu->b = (uint8_t)val; break;
        case 0xA: cpu->cc = (uint8_t)val; break;
        case 0xB: cpu->dp = (uint8_t)val; break;
        default:  break;
    }
}

/* Single-operand RMW / JMP / CLR operations (opcodes 0x0x, 0x6x, 0x7x) */
static int exec_mem_unary(m6809_cpu_t *cpu, uint8_t lo_nib, uint16_t ea, int base_cycles) {
    switch (lo_nib) {
        case 0x0: wr8(cpu, ea, alu_neg8(cpu, rd8(cpu, ea))); return base_cycles;
        case 0x3: wr8(cpu, ea, alu_com8(cpu, rd8(cpu, ea))); return base_cycles;
        case 0x4: wr8(cpu, ea, alu_lsr8(cpu, rd8(cpu, ea))); return base_cycles;
        case 0x6: wr8(cpu, ea, alu_ror8(cpu, rd8(cpu, ea))); return base_cycles;
        case 0x7: wr8(cpu, ea, alu_asr8(cpu, rd8(cpu, ea))); return base_cycles;
        case 0x8: wr8(cpu, ea, alu_asl8(cpu, rd8(cpu, ea))); return base_cycles;
        case 0x9: wr8(cpu, ea, alu_rol8(cpu, rd8(cpu, ea))); return base_cycles;
        case 0xA: wr8(cpu, ea, alu_dec8(cpu, rd8(cpu, ea))); return base_cycles;
        case 0xC: wr8(cpu, ea, alu_inc8(cpu, rd8(cpu, ea))); return base_cycles;
        case 0xD: set_nzv0_8(cpu, rd8(cpu, ea)); return base_cycles;
        case 0xE: cpu->pc = ea; return base_cycles - 3;
        case 0xF:
            wr8(cpu, ea, 0u);
            cpu->cc &= (uint8_t)~(M6809_CC_N | M6809_CC_V | M6809_CC_C);
            cpu->cc |= M6809_CC_Z;
            return base_cycles;
        default:
            cpu->undef_op_count++;
            return 2;
    }
}

static int exec_reg_unary(m6809_cpu_t *cpu, uint8_t lo_nib, uint8_t *reg) {
    switch (lo_nib) {
        case 0x0: *reg = alu_neg8(cpu, *reg); return 2;
        case 0x3: *reg = alu_com8(cpu, *reg); return 2;
        case 0x4: *reg = alu_lsr8(cpu, *reg); return 2;
        case 0x6: *reg = alu_ror8(cpu, *reg); return 2;
        case 0x7: *reg = alu_asr8(cpu, *reg); return 2;
        case 0x8: *reg = alu_asl8(cpu, *reg); return 2;
        case 0x9: *reg = alu_rol8(cpu, *reg); return 2;
        case 0xA: *reg = alu_dec8(cpu, *reg); return 2;
        case 0xC: *reg = alu_inc8(cpu, *reg); return 2;
        case 0xD: set_nzv0_8(cpu, *reg); return 2;
        case 0xF:
            *reg = 0u;
            cpu->cc &= (uint8_t)~(M6809_CC_N | M6809_CC_V | M6809_CC_C);
            cpu->cc |= M6809_CC_Z;
            return 2;
        default:
            cpu->undef_op_count++;
            return 2;
    }
}

/* Page 1 (0x10 prefix) */
static int exec_page1(m6809_cpu_t *cpu) {
    uint8_t op = fetch8(cpu);
    int extra = 0;

    /* Long conditional branches 0x10 0x21..0x2F */
    if (op >= 0x21u && op <= 0x2Fu) {
        uint16_t off = fetch16(cpu);
        if (branch_cond(cpu, op)) {
            cpu->pc = (uint16_t)(cpu->pc + off);
            return 6;
        }
        return 5;
    }

    switch (op) {
        case 0x3F: /* SWI2 */
            cpu->cc |= M6809_CC_E;
            push_entire_s(cpu);
            cpu->pc = rd16(cpu, 0xFFF4u);
            return 20;

        /* CMPD */
        case 0x83: (void)alu_sub16(cpu, get_d(cpu), fetch16(cpu)); return 5;
        case 0x93: (void)alu_sub16(cpu, get_d(cpu), rd16(cpu, ea_direct(cpu))); return 7;
        case 0xA3: (void)alu_sub16(cpu, get_d(cpu), rd16(cpu, ea_indexed(cpu, &extra))); return 7 + extra;
        case 0xB3: (void)alu_sub16(cpu, get_d(cpu), rd16(cpu, ea_extended(cpu))); return 8;

        /* CMPY */
        case 0x8C: (void)alu_sub16(cpu, cpu->y, fetch16(cpu)); return 5;
        case 0x9C: (void)alu_sub16(cpu, cpu->y, rd16(cpu, ea_direct(cpu))); return 7;
        case 0xAC: (void)alu_sub16(cpu, cpu->y, rd16(cpu, ea_indexed(cpu, &extra))); return 7 + extra;
        case 0xBC: (void)alu_sub16(cpu, cpu->y, rd16(cpu, ea_extended(cpu))); return 8;

        /* LDY */
        case 0x8E: cpu->y = fetch16(cpu); set_nzv0_16(cpu, cpu->y); return 4;
        case 0x9E: cpu->y = rd16(cpu, ea_direct(cpu)); set_nzv0_16(cpu, cpu->y); return 6;
        case 0xAE: cpu->y = rd16(cpu, ea_indexed(cpu, &extra)); set_nzv0_16(cpu, cpu->y); return 6 + extra;
        case 0xBE: cpu->y = rd16(cpu, ea_extended(cpu)); set_nzv0_16(cpu, cpu->y); return 7;

        /* STY */
        case 0x9F: wr16(cpu, ea_direct(cpu), cpu->y); set_nzv0_16(cpu, cpu->y); return 6;
        case 0xAF: wr16(cpu, ea_indexed(cpu, &extra), cpu->y); set_nzv0_16(cpu, cpu->y); return 6 + extra;
        case 0xBF: wr16(cpu, ea_extended(cpu), cpu->y); set_nzv0_16(cpu, cpu->y); return 7;

        /* LDS */
        case 0xCE: set_s(cpu, fetch16(cpu)); set_nzv0_16(cpu, cpu->s); return 4;
        case 0xDE: set_s(cpu, rd16(cpu, ea_direct(cpu))); set_nzv0_16(cpu, cpu->s); return 6;
        case 0xEE: set_s(cpu, rd16(cpu, ea_indexed(cpu, &extra))); set_nzv0_16(cpu, cpu->s); return 6 + extra;
        case 0xFE: set_s(cpu, rd16(cpu, ea_extended(cpu))); set_nzv0_16(cpu, cpu->s); return 7;

        /* STS */
        case 0xDF: wr16(cpu, ea_direct(cpu), cpu->s); set_nzv0_16(cpu, cpu->s); return 6;
        case 0xEF: wr16(cpu, ea_indexed(cpu, &extra), cpu->s); set_nzv0_16(cpu, cpu->s); return 6 + extra;
        case 0xFF: wr16(cpu, ea_extended(cpu), cpu->s); set_nzv0_16(cpu, cpu->s); return 7;

        default:
            cpu->undef_op_count++;
            return 2;
    }
}

/* Page 2 (0x11 prefix) */
static int exec_page2(m6809_cpu_t *cpu) {
    uint8_t op = fetch8(cpu);
    int extra = 0;

    switch (op) {
        case 0x3F: /* SWI3 */
            cpu->cc |= M6809_CC_E;
            push_entire_s(cpu);
            cpu->pc = rd16(cpu, 0xFFF2u);
            return 20;

        /* CMPU */
        case 0x83: (void)alu_sub16(cpu, cpu->u, fetch16(cpu)); return 5;
        case 0x93: (void)alu_sub16(cpu, cpu->u, rd16(cpu, ea_direct(cpu))); return 7;
        case 0xA3: (void)alu_sub16(cpu, cpu->u, rd16(cpu, ea_indexed(cpu, &extra))); return 7 + extra;
        case 0xB3: (void)alu_sub16(cpu, cpu->u, rd16(cpu, ea_extended(cpu))); return 8;

        /* CMPS */
        case 0x8C: (void)alu_sub16(cpu, cpu->s, fetch16(cpu)); return 5;
        case 0x9C: (void)alu_sub16(cpu, cpu->s, rd16(cpu, ea_direct(cpu))); return 7;
        case 0xAC: (void)alu_sub16(cpu, cpu->s, rd16(cpu, ea_indexed(cpu, &extra))); return 7 + extra;
        case 0xBC: (void)alu_sub16(cpu, cpu->s, rd16(cpu, ea_extended(cpu))); return 8;

        default:
            cpu->undef_op_count++;
            return 2;
    }
}

/* Public API */
void m6809_init(m6809_cpu_t *cpu) {
    memset(cpu, 0, sizeof(*cpu));
    cpu->cc = M6809_CC_I | M6809_CC_F;
}

void m6809_reset(m6809_cpu_t *cpu) {
    cpu->a = 0;
    cpu->b = 0;
    cpu->dp = 0;
    cpu->cc = M6809_CC_I | M6809_CC_F;
    cpu->x = 0;
    cpu->y = 0;
    cpu->u = 0;
    cpu->s = 0;
    cpu->irq_line = false;
    cpu->firq_line = false;
    cpu->nmi_pending = false;
    cpu->nmi_armed = false;
    cpu->sync_wait = false;
    cpu->cwai_wait = false;
    cpu->halted = false;
    cpu->cycles = 0;
    cpu->insn_count = 0;
    cpu->irq_count = 0;
    cpu->firq_count = 0;
    cpu->undef_op_count = 0;
    cpu->pc = rd16(cpu, 0xFFFEu);
}

void m6809_set_irq(m6809_cpu_t *cpu, bool active) {
    cpu->irq_line = active;
}

void m6809_set_firq(m6809_cpu_t *cpu, bool active) {
    cpu->firq_line = active;
}

void m6809_trigger_nmi(m6809_cpu_t *cpu) {
    if (cpu->nmi_armed) {
        cpu->nmi_pending = true;
    }
}

int m6809_step(m6809_cpu_t *cpu) {
    if (cpu->halted) {
        cpu->cycles += 2;
        return 2;
    }

    /* Handle CWAI waiting state */
    if (cpu->cwai_wait) {
        if (cpu->nmi_pending && cpu->nmi_armed) {
            cpu->nmi_pending = false;
            cpu->cwai_wait = false;
            cpu->cc |= M6809_CC_I | M6809_CC_F;
            cpu->pc = rd16(cpu, 0xFFFCu);
            cpu->cycles += 7;
            return 7;
        }
        if (cpu->firq_line && !(cpu->cc & M6809_CC_F)) {
            cpu->cwai_wait = false;
            cpu->cc |= M6809_CC_I | M6809_CC_F;
            cpu->pc = rd16(cpu, 0xFFF6u);
            cpu->firq_count++;
            cpu->cycles += 7;
            return 7;
        }
        if (cpu->irq_line && !(cpu->cc & M6809_CC_I)) {
            cpu->cwai_wait = false;
            cpu->cc |= M6809_CC_I;
            cpu->pc = rd16(cpu, 0xFFF8u);
            cpu->irq_count++;
            cpu->cycles += 7;
            return 7;
        }
        cpu->cycles += 2;
        return 2;
    }

    /* Handle SYNC waiting state */
    if (cpu->sync_wait) {
        if ((cpu->nmi_pending && cpu->nmi_armed) || cpu->firq_line || cpu->irq_line) {
            cpu->sync_wait = false;
        } else {
            cpu->cycles += 2;
            return 2;
        }
    }

    /* Check pending interrupts (priority: NMI > FIRQ > IRQ) */
    if (cpu->nmi_pending && cpu->nmi_armed) {
        cpu->nmi_pending = false;
        cpu->cc |= M6809_CC_E;
        push_entire_s(cpu);
        cpu->cc |= M6809_CC_I | M6809_CC_F;
        cpu->pc = rd16(cpu, 0xFFFCu);
        cpu->cycles += 19;
        return 19;
    }
    if (cpu->firq_line && !(cpu->cc & M6809_CC_F)) {
        cpu->cc &= (uint8_t)~M6809_CC_E;
        push_s16(cpu, cpu->pc);
        push_s8(cpu, cpu->cc);
        cpu->cc |= M6809_CC_I | M6809_CC_F;
        cpu->pc = rd16(cpu, 0xFFF6u);
        cpu->firq_count++;
        cpu->cycles += 10;
        return 10;
    }
    if (cpu->irq_line && !(cpu->cc & M6809_CC_I)) {
        cpu->cc |= M6809_CC_E;
        push_entire_s(cpu);
        cpu->cc |= M6809_CC_I;
        cpu->pc = rd16(cpu, 0xFFF8u);
        cpu->irq_count++;
        cpu->cycles += 19;
        return 19;
    }

    uint8_t op = fetch8(cpu);
    int cyc = 2;
    int extra = 0;
    uint16_t ea;
    uint8_t m8;
    uint16_t m16;

    if (op <= 0x0Fu) {
        /* Direct-page unary/JMP/CLR */
        ea = ea_direct(cpu);
        cyc = exec_mem_unary(cpu, op, ea, 6);
    } else if (op >= 0x20u && op <= 0x2Fu) {
        /* Short conditional branches */
        int8_t off = (int8_t)fetch8(cpu);
        if (branch_cond(cpu, op)) {
            cpu->pc = (uint16_t)(cpu->pc + (int16_t)off);
        }
        cyc = 3;
    } else if (op >= 0x40u && op <= 0x4Fu) {
        /* Inherent A */
        cyc = exec_reg_unary(cpu, op & 0x0Fu, &cpu->a);
    } else if (op >= 0x50u && op <= 0x5Fu) {
        /* Inherent B */
        cyc = exec_reg_unary(cpu, op & 0x0Fu, &cpu->b);
    } else if (op >= 0x60u && op <= 0x6Fu) {
        /* Indexed unary/JMP/CLR */
        ea = ea_indexed(cpu, &extra);
        cyc = exec_mem_unary(cpu, op & 0x0Fu, ea, 6) + extra;
    } else if (op >= 0x70u && op <= 0x7Fu) {
        /* Extended unary/JMP/CLR */
        ea = ea_extended(cpu);
        cyc = exec_mem_unary(cpu, op & 0x0Fu, ea, 7);
    } else if (op >= 0x80u && op <= 0xBFu) {
        /* Group 0x80..0xBF: A / D / X / BSR / JSR */
        uint8_t mode = (op >> 4) & 3u; /* 0=Imm, 1=Dir, 2=Idx, 3=Ext */
        uint8_t lo = op & 0x0Fu;

        if (lo == 0x0Du) {
            /* BSR / JSR */
            if (mode == 0u) {
                int8_t off = (int8_t)fetch8(cpu);
                push_s16(cpu, cpu->pc);
                cpu->pc = (uint16_t)(cpu->pc + (int16_t)off);
                cyc = 7;
            } else {
                if (mode == 1u)      { ea = ea_direct(cpu); cyc = 7; }
                else if (mode == 2u) { ea = ea_indexed(cpu, &extra); cyc = 7 + extra; }
                else                 { ea = ea_extended(cpu); cyc = 8; }
                push_s16(cpu, cpu->pc);
                cpu->pc = ea;
            }
        } else if (lo == 0x07u) {
            /* STA */
            if (mode == 0u) {
                cpu->undef_op_count++;
                cyc = 2;
            } else {
                if (mode == 1u)      { ea = ea_direct(cpu); cyc = 4; }
                else if (mode == 2u) { ea = ea_indexed(cpu, &extra); cyc = 4 + extra; }
                else                 { ea = ea_extended(cpu); cyc = 5; }
                wr8(cpu, ea, cpu->a);
                set_nzv0_8(cpu, cpu->a);
            }
        } else if (lo == 0x0Fu) {
            /* STX */
            if (mode == 0u) {
                cpu->undef_op_count++;
                cyc = 2;
            } else {
                if (mode == 1u)      { ea = ea_direct(cpu); cyc = 5; }
                else if (mode == 2u) { ea = ea_indexed(cpu, &extra); cyc = 5 + extra; }
                else                 { ea = ea_extended(cpu); cyc = 6; }
                wr16(cpu, ea, cpu->x);
                set_nzv0_16(cpu, cpu->x);
            }
        } else if (lo == 0x03u || lo == 0x0Cu || lo == 0x0Eu) {
            /* 16-bit operand: SUBD (3), CMPX (C), LDX (E) */
            if (mode == 0u)      { m16 = fetch16(cpu); cyc = (lo == 0x0Eu) ? 3 : 4; }
            else if (mode == 1u) { m16 = rd16(cpu, ea_direct(cpu)); cyc = (lo == 0x0Eu) ? 5 : 6; }
            else if (mode == 2u) { m16 = rd16(cpu, ea_indexed(cpu, &extra)); cyc = ((lo == 0x0Eu) ? 5 : 6) + extra; }
            else                 { m16 = rd16(cpu, ea_extended(cpu)); cyc = (lo == 0x0Eu) ? 6 : 7; }

            if (lo == 0x03u) {
                set_d(cpu, alu_sub16(cpu, get_d(cpu), m16));
            } else if (lo == 0x0Cu) {
                (void)alu_sub16(cpu, cpu->x, m16);
            } else {
                cpu->x = m16;
                set_nzv0_16(cpu, cpu->x);
            }
        } else {
            /* 8-bit operand on A */
            if (mode == 0u)      { m8 = fetch8(cpu); cyc = 2; }
            else if (mode == 1u) { m8 = rd8(cpu, ea_direct(cpu)); cyc = 4; }
            else if (mode == 2u) { m8 = rd8(cpu, ea_indexed(cpu, &extra)); cyc = 4 + extra; }
            else                 { m8 = rd8(cpu, ea_extended(cpu)); cyc = 5; }

            switch (lo) {
                case 0x00: cpu->a = alu_sub8(cpu, cpu->a, m8, 0); break;
                case 0x01: (void)alu_sub8(cpu, cpu->a, m8, 0); break;
                case 0x02: cpu->a = alu_sub8(cpu, cpu->a, m8, (cpu->cc & M6809_CC_C) ? 1u : 0u); break;
                case 0x04: cpu->a &= m8; set_nzv0_8(cpu, cpu->a); break;
                case 0x05: set_nzv0_8(cpu, (uint8_t)(cpu->a & m8)); break;
                case 0x06: cpu->a = m8; set_nzv0_8(cpu, cpu->a); break;
                case 0x08: cpu->a ^= m8; set_nzv0_8(cpu, cpu->a); break;
                case 0x09: cpu->a = alu_add8(cpu, cpu->a, m8, (cpu->cc & M6809_CC_C) ? 1u : 0u); break;
                case 0x0A: cpu->a |= m8; set_nzv0_8(cpu, cpu->a); break;
                case 0x0B: cpu->a = alu_add8(cpu, cpu->a, m8, 0); break;
                default: break;
            }
        }
    } else if (op >= 0xC0u) {
        /* Group 0xC0..0xFF: B / D / U */
        uint8_t mode = (op >> 4) & 3u; /* 0=Imm, 1=Dir, 2=Idx, 3=Ext */
        uint8_t lo = op & 0x0Fu;

        if (lo == 0x07u) {
            /* STB */
            if (mode == 0u) {
                cpu->undef_op_count++;
                cyc = 2;
            } else {
                if (mode == 1u)      { ea = ea_direct(cpu); cyc = 4; }
                else if (mode == 2u) { ea = ea_indexed(cpu, &extra); cyc = 4 + extra; }
                else                 { ea = ea_extended(cpu); cyc = 5; }
                wr8(cpu, ea, cpu->b);
                set_nzv0_8(cpu, cpu->b);
            }
        } else if (lo == 0x0Du) {
            /* STD */
            if (mode == 0u) {
                cpu->undef_op_count++;
                cyc = 2;
            } else {
                if (mode == 1u)      { ea = ea_direct(cpu); cyc = 5; }
                else if (mode == 2u) { ea = ea_indexed(cpu, &extra); cyc = 5 + extra; }
                else                 { ea = ea_extended(cpu); cyc = 6; }
                m16 = get_d(cpu);
                wr16(cpu, ea, m16);
                set_nzv0_16(cpu, m16);
            }
        } else if (lo == 0x0Fu) {
            /* STU */
            if (mode == 0u) {
                cpu->undef_op_count++;
                cyc = 2;
            } else {
                if (mode == 1u)      { ea = ea_direct(cpu); cyc = 5; }
                else if (mode == 2u) { ea = ea_indexed(cpu, &extra); cyc = 5 + extra; }
                else                 { ea = ea_extended(cpu); cyc = 6; }
                wr16(cpu, ea, cpu->u);
                set_nzv0_16(cpu, cpu->u);
            }
        } else if (lo == 0x03u || lo == 0x0Cu || lo == 0x0Eu) {
            /* 16-bit operand: ADDD (3), LDD (C), LDU (E) */
            if (mode == 0u)      { m16 = fetch16(cpu); cyc = (lo == 0x03u) ? 4 : 3; }
            else if (mode == 1u) { m16 = rd16(cpu, ea_direct(cpu)); cyc = (lo == 0x03u) ? 6 : 5; }
            else if (mode == 2u) { m16 = rd16(cpu, ea_indexed(cpu, &extra)); cyc = ((lo == 0x03u) ? 6 : 5) + extra; }
            else                 { m16 = rd16(cpu, ea_extended(cpu)); cyc = (lo == 0x03u) ? 7 : 6; }

            if (lo == 0x03u) {
                set_d(cpu, alu_add16(cpu, get_d(cpu), m16));
            } else if (lo == 0x0Cu) {
                set_d(cpu, m16);
                set_nzv0_16(cpu, m16);
            } else {
                cpu->u = m16;
                set_nzv0_16(cpu, cpu->u);
            }
        } else {
            /* 8-bit operand on B */
            if (mode == 0u)      { m8 = fetch8(cpu); cyc = 2; }
            else if (mode == 1u) { m8 = rd8(cpu, ea_direct(cpu)); cyc = 4; }
            else if (mode == 2u) { m8 = rd8(cpu, ea_indexed(cpu, &extra)); cyc = 4 + extra; }
            else                 { m8 = rd8(cpu, ea_extended(cpu)); cyc = 5; }

            switch (lo) {
                case 0x00: cpu->b = alu_sub8(cpu, cpu->b, m8, 0); break;
                case 0x01: (void)alu_sub8(cpu, cpu->b, m8, 0); break;
                case 0x02: cpu->b = alu_sub8(cpu, cpu->b, m8, (cpu->cc & M6809_CC_C) ? 1u : 0u); break;
                case 0x04: cpu->b &= m8; set_nzv0_8(cpu, cpu->b); break;
                case 0x05: set_nzv0_8(cpu, (uint8_t)(cpu->b & m8)); break;
                case 0x06: cpu->b = m8; set_nzv0_8(cpu, cpu->b); break;
                case 0x08: cpu->b ^= m8; set_nzv0_8(cpu, cpu->b); break;
                case 0x09: cpu->b = alu_add8(cpu, cpu->b, m8, (cpu->cc & M6809_CC_C) ? 1u : 0u); break;
                case 0x0A: cpu->b |= m8; set_nzv0_8(cpu, cpu->b); break;
                case 0x0B: cpu->b = alu_add8(cpu, cpu->b, m8, 0); break;
                default: break;
            }
        }
    } else {
        /* 0x10..0x1F and 0x30..0x3F */
        switch (op) {
            case 0x10: cyc = exec_page1(cpu); break;
            case 0x11: cyc = exec_page2(cpu); break;
            case 0x12: /* NOP */ cyc = 2; break;
            case 0x13: /* SYNC */
                cpu->sync_wait = true;
                cyc = 4;
                break;
            case 0x16: /* LBRA */
                m16 = fetch16(cpu);
                cpu->pc = (uint16_t)(cpu->pc + m16);
                cyc = 5;
                break;
            case 0x17: /* LBSR */
                m16 = fetch16(cpu);
                push_s16(cpu, cpu->pc);
                cpu->pc = (uint16_t)(cpu->pc + m16);
                cyc = 9;
                break;
            case 0x19: /* DAA */
                alu_daa(cpu);
                cyc = 2;
                break;
            case 0x1A: /* ORCC */
                cpu->cc |= fetch8(cpu);
                cyc = 3;
                break;
            case 0x1C: /* ANDCC */
                cpu->cc &= fetch8(cpu);
                cyc = 3;
                break;
            case 0x1D: /* SEX */
                cpu->a = (cpu->b & 0x80u) ? 0xFFu : 0x00u;
                set_nz16(cpu, get_d(cpu));
                cyc = 2;
                break;
            case 0x1E: /* EXG */
            {
                uint8_t pb = fetch8(cpu);
                uint8_t r1 = (pb >> 4) & 0x0Fu;
                uint8_t r2 = pb & 0x0Fu;
                uint16_t v1 = tfr_get_reg(cpu, r1);
                uint16_t v2 = tfr_get_reg(cpu, r2);
                tfr_set_reg(cpu, r1, v2);
                tfr_set_reg(cpu, r2, v1);
                cyc = 8;
                break;
            }
            case 0x1F: /* TFR */
            {
                uint8_t pb = fetch8(cpu);
                uint8_t src = (pb >> 4) & 0x0Fu;
                uint8_t dst = pb & 0x0Fu;
                uint16_t v = tfr_get_reg(cpu, src);
                tfr_set_reg(cpu, dst, v);
                cyc = 6;
                break;
            }
            case 0x30: /* LEAX */
                cpu->x = ea_indexed(cpu, &extra);
                if (cpu->x == 0u) cpu->cc |= M6809_CC_Z;
                else              cpu->cc &= (uint8_t)~M6809_CC_Z;
                cyc = 4 + extra;
                break;
            case 0x31: /* LEAY */
                cpu->y = ea_indexed(cpu, &extra);
                if (cpu->y == 0u) cpu->cc |= M6809_CC_Z;
                else              cpu->cc &= (uint8_t)~M6809_CC_Z;
                cyc = 4 + extra;
                break;
            case 0x32: /* LEAS */
                set_s(cpu, ea_indexed(cpu, &extra));
                cyc = 4 + extra;
                break;
            case 0x33: /* LEAU */
                cpu->u = ea_indexed(cpu, &extra);
                cyc = 4 + extra;
                break;
            case 0x34: /* PSHS */
            {
                uint8_t mask = fetch8(cpu);
                cyc = 5;
                if (mask & 0x80u) { push_s16(cpu, cpu->pc); cyc += 2; }
                if (mask & 0x40u) { push_s16(cpu, cpu->u);  cyc += 2; }
                if (mask & 0x20u) { push_s16(cpu, cpu->y);  cyc += 2; }
                if (mask & 0x10u) { push_s16(cpu, cpu->x);  cyc += 2; }
                if (mask & 0x08u) { push_s8(cpu, cpu->dp);  cyc += 1; }
                if (mask & 0x04u) { push_s8(cpu, cpu->b);   cyc += 1; }
                if (mask & 0x02u) { push_s8(cpu, cpu->a);   cyc += 1; }
                if (mask & 0x01u) { push_s8(cpu, cpu->cc);  cyc += 1; }
                break;
            }
            case 0x35: /* PULS */
            {
                uint8_t mask = fetch8(cpu);
                cyc = 5;
                if (mask & 0x01u) { cpu->cc = pull_s8(cpu);  cyc += 1; }
                if (mask & 0x02u) { cpu->a  = pull_s8(cpu);  cyc += 1; }
                if (mask & 0x04u) { cpu->b  = pull_s8(cpu);  cyc += 1; }
                if (mask & 0x08u) { cpu->dp = pull_s8(cpu);  cyc += 1; }
                if (mask & 0x10u) { cpu->x  = pull_s16(cpu); cyc += 2; }
                if (mask & 0x20u) { cpu->y  = pull_s16(cpu); cyc += 2; }
                if (mask & 0x40u) { cpu->u  = pull_s16(cpu); cyc += 2; }
                if (mask & 0x80u) { cpu->pc = pull_s16(cpu); cyc += 2; }
                break;
            }
            case 0x36: /* PSHU */
            {
                uint8_t mask = fetch8(cpu);
                cyc = 5;
                if (mask & 0x80u) { push_u16(cpu, cpu->pc); cyc += 2; }
                if (mask & 0x40u) { push_u16(cpu, cpu->s);  cyc += 2; }
                if (mask & 0x20u) { push_u16(cpu, cpu->y);  cyc += 2; }
                if (mask & 0x10u) { push_u16(cpu, cpu->x);  cyc += 2; }
                if (mask & 0x08u) { push_u8(cpu, cpu->dp);  cyc += 1; }
                if (mask & 0x04u) { push_u8(cpu, cpu->b);   cyc += 1; }
                if (mask & 0x02u) { push_u8(cpu, cpu->a);   cyc += 1; }
                if (mask & 0x01u) { push_u8(cpu, cpu->cc);  cyc += 1; }
                break;
            }
            case 0x37: /* PULU */
            {
                uint8_t mask = fetch8(cpu);
                cyc = 5;
                if (mask & 0x01u) { cpu->cc = pull_u8(cpu);   cyc += 1; }
                if (mask & 0x02u) { cpu->a  = pull_u8(cpu);   cyc += 1; }
                if (mask & 0x04u) { cpu->b  = pull_u8(cpu);   cyc += 1; }
                if (mask & 0x08u) { cpu->dp = pull_u8(cpu);   cyc += 1; }
                if (mask & 0x10u) { cpu->x  = pull_u16(cpu);  cyc += 2; }
                if (mask & 0x20u) { cpu->y  = pull_u16(cpu);  cyc += 2; }
                if (mask & 0x40u) { set_s(cpu, pull_u16(cpu)); cyc += 2; }
                if (mask & 0x80u) { cpu->pc = pull_u16(cpu);  cyc += 2; }
                break;
            }
            case 0x39: /* RTS */
                cpu->pc = pull_s16(cpu);
                cyc = 5;
                break;
            case 0x3A: /* ABX */
                cpu->x = (uint16_t)(cpu->x + (uint16_t)cpu->b);
                cyc = 3;
                break;
            case 0x3B: /* RTI */
                cpu->cc = pull_s8(cpu);
                if (cpu->cc & M6809_CC_E) {
                    cpu->a  = pull_s8(cpu);
                    cpu->b  = pull_s8(cpu);
                    cpu->dp = pull_s8(cpu);
                    cpu->x  = pull_s16(cpu);
                    cpu->y  = pull_s16(cpu);
                    cpu->u  = pull_s16(cpu);
                    cpu->pc = pull_s16(cpu);
                    cyc = 15;
                } else {
                    cpu->pc = pull_s16(cpu);
                    cyc = 6;
                }
                break;
            case 0x3C: /* CWAI */
                cpu->cc &= fetch8(cpu);
                cpu->cc |= M6809_CC_E;
                push_entire_s(cpu);
                cpu->cwai_wait = true;
                cyc = 20;
                break;
            case 0x3D: /* MUL */
            {
                uint16_t prod = (uint16_t)cpu->a * (uint16_t)cpu->b;
                set_d(cpu, prod);
                cpu->cc &= (uint8_t)~(M6809_CC_Z | M6809_CC_C);
                if (prod == 0u)      cpu->cc |= M6809_CC_Z;
                if (prod & 0x0080u)  cpu->cc |= M6809_CC_C;
                cyc = 11;
                break;
            }
            case 0x3F: /* SWI */
                cpu->cc |= M6809_CC_E;
                push_entire_s(cpu);
                cpu->cc |= M6809_CC_I | M6809_CC_F;
                cpu->pc = rd16(cpu, 0xFFFAu);
                cyc = 19;
                break;
            default:
                cpu->undef_op_count++;
                cyc = 2;
                break;
        }
    }

    cpu->insn_count++;
    cpu->cycles += (uint64_t)cyc;
    return cyc;
}
