#include "cpu_x86.h"
#include "emu_common.h"
#include <math.h>
#include <string.h>

/* ============================================================================
 * Intel 80186 / 80286 (Real Mode) + Intel 80287 FPU CPU Core
 * ============================================================================ */

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static const uint8_t k_parity[256] = {
    1,0,0,1,0,1,1,0,0,1,1,0,1,0,0,1, 0,1,1,0,1,0,0,1,1,0,0,1,0,1,1,0,
    0,1,1,0,1,0,0,1,1,0,0,1,0,1,1,0, 1,0,0,1,0,1,1,0,0,1,1,0,1,0,0,1,
    0,1,1,0,1,0,0,1,1,0,0,1,0,1,1,0, 1,0,0,1,0,1,1,0,0,1,1,0,1,0,0,1,
    1,0,0,1,0,1,1,0,0,1,1,0,1,0,0,1, 0,1,1,0,1,0,0,1,1,0,0,1,0,1,1,0,
    0,1,1,0,1,0,0,1,1,0,0,1,0,1,1,0, 1,0,0,1,0,1,1,0,0,1,1,0,1,0,0,1,
    1,0,0,1,0,1,1,0,0,1,1,0,1,0,0,1, 0,1,1,0,1,0,0,1,1,0,0,1,0,1,1,0,
    1,0,0,1,0,1,1,0,0,1,1,0,1,0,0,1, 0,1,1,0,1,0,0,1,1,0,0,1,0,1,1,0,
    0,1,1,0,1,0,0,1,1,0,0,1,0,1,1,0, 1,0,0,1,0,1,1,0,0,1,1,0,1,0,0,1,
};

/* --- Bus & Memory Helpers --- */

static inline uint32_t x86_phys(uint16_t seg, uint16_t off) {
    return (((uint32_t)seg << 4) + (uint32_t)off) & 0xFFFFFU;
}

static inline uint8_t mem_r8(x86_cpu_t *cpu, uint16_t seg, uint16_t off) {
    if (!cpu->mem_read8) return 0xFFU;
    return cpu->mem_read8(cpu->bus_ctx, x86_phys(seg, off));
}

static inline void mem_w8(x86_cpu_t *cpu, uint16_t seg, uint16_t off, uint8_t val) {
    if (cpu->mem_write8) cpu->mem_write8(cpu->bus_ctx, x86_phys(seg, off), val);
}

static inline uint16_t mem_r16(x86_cpu_t *cpu, uint16_t seg, uint16_t off) {
    if (off != 0xFFFFU && cpu->mem_read16) {
        return cpu->mem_read16(cpu->bus_ctx, x86_phys(seg, off));
    }
    uint8_t lo = mem_r8(cpu, seg, off);
    uint8_t hi = mem_r8(cpu, seg, (uint16_t)(off + 1U));
    return (uint16_t)((uint16_t)lo | ((uint16_t)hi << 8));
}

static inline void mem_w16(x86_cpu_t *cpu, uint16_t seg, uint16_t off, uint16_t val) {
    if (off != 0xFFFFU && cpu->mem_write16) {
        cpu->mem_write16(cpu->bus_ctx, x86_phys(seg, off), val);
        return;
    }
    mem_w8(cpu, seg, off, (uint8_t)(val & 0xFFU));
    mem_w8(cpu, seg, (uint16_t)(off + 1U), (uint8_t)(val >> 8));
}

static inline uint8_t io_r8(x86_cpu_t *cpu, uint16_t port) {
    if (!cpu->io_read8) return 0xFFU;
    return cpu->io_read8(cpu->bus_ctx, port);
}

static inline void io_w8(x86_cpu_t *cpu, uint16_t port, uint8_t val) {
    if (cpu->io_write8) cpu->io_write8(cpu->bus_ctx, port, val);
}

static inline uint16_t io_r16(x86_cpu_t *cpu, uint16_t port) {
    if (cpu->io_read16) return cpu->io_read16(cpu->bus_ctx, port);
    uint8_t lo = io_r8(cpu, port);
    uint8_t hi = io_r8(cpu, (uint16_t)(port + 1U));
    return (uint16_t)((uint16_t)lo | ((uint16_t)hi << 8));
}

static inline void io_w16(x86_cpu_t *cpu, uint16_t port, uint16_t val) {
    if (cpu->io_write16) {
        cpu->io_write16(cpu->bus_ctx, port, val);
        return;
    }
    io_w8(cpu, port, (uint8_t)(val & 0xFFU));
    io_w8(cpu, (uint16_t)(port + 1U), (uint8_t)(val >> 8));
}

static inline uint8_t fetch8(x86_cpu_t *cpu) {
    uint8_t v = mem_r8(cpu, cpu->sregs[X86_SEG_CS], cpu->ip);
    cpu->ip++;
    return v;
}

static inline uint16_t fetch16(x86_cpu_t *cpu) {
    uint16_t v = mem_r16(cpu, cpu->sregs[X86_SEG_CS], cpu->ip);
    cpu->ip = (uint16_t)(cpu->ip + 2U);
    return v;
}

static inline void push16(x86_cpu_t *cpu, uint16_t val) {
    cpu->regs[X86_REG_SP] = (uint16_t)(cpu->regs[X86_REG_SP] - 2U);
    mem_w16(cpu, cpu->sregs[X86_SEG_SS], cpu->regs[X86_REG_SP], val);
}

static inline uint16_t pop16(x86_cpu_t *cpu) {
    uint16_t v = mem_r16(cpu, cpu->sregs[X86_SEG_SS], cpu->regs[X86_REG_SP]);
    cpu->regs[X86_REG_SP] = (uint16_t)(cpu->regs[X86_REG_SP] + 2U);
    return v;
}

/* --- Register & Flag Helpers --- */

static inline uint8_t get_r8(const x86_cpu_t *cpu, int idx) {
    uint16_t r = cpu->regs[idx & 3];
    return (idx & 4) ? (uint8_t)(r >> 8) : (uint8_t)(r & 0xFFU);
}

static inline void set_r8(x86_cpu_t *cpu, int idx, uint8_t val) {
    uint16_t *r = &cpu->regs[idx & 3];
    if (idx & 4)
        *r = (uint16_t)((*r & 0x00FFU) | ((uint16_t)val << 8));
    else
        *r = (uint16_t)((*r & 0xFF00U) | (uint16_t)val);
}

static inline uint16_t norm_flags(const x86_cpu_t *cpu, uint16_t f) {
    f = (uint16_t)((f & 0x0FD5U) | 0x0002U);
    if (cpu->model == X86_MODEL_80186) {
        f |= 0xF000U;
    }
    return f;
}

static inline void set_flag(x86_cpu_t *cpu, uint16_t mask, bool cond) {
    if (cond) cpu->flags |= mask;
    else      cpu->flags &= (uint16_t)~mask;
}

static inline void set_szp8(x86_cpu_t *cpu, uint8_t val) {
    uint16_t f = cpu->flags & (uint16_t)~(X86_FLAG_SF | X86_FLAG_ZF | X86_FLAG_PF);
    if (val == 0)          f |= X86_FLAG_ZF;
    if (val & 0x80U)       f |= X86_FLAG_SF;
    if (k_parity[val])     f |= X86_FLAG_PF;
    cpu->flags = f;
}

static inline void set_szp16(x86_cpu_t *cpu, uint16_t val) {
    uint16_t f = cpu->flags & (uint16_t)~(X86_FLAG_SF | X86_FLAG_ZF | X86_FLAG_PF);
    if (val == 0)                 f |= X86_FLAG_ZF;
    if (val & 0x8000U)            f |= X86_FLAG_SF;
    if (k_parity[val & 0xFFU])    f |= X86_FLAG_PF;
    cpu->flags = f;
}

/* --- ModR/M Decoding --- */

typedef struct {
    uint8_t  mod;
    uint8_t  reg;
    uint8_t  rm;
    uint16_t seg;
    uint16_t off;
} modrm_t;

static inline void decode_modrm(x86_cpu_t *cpu, int seg_ovr, modrm_t *m) {
    uint8_t b = fetch8(cpu);
    m->mod = (uint8_t)((b >> 6) & 3U);
    m->reg = (uint8_t)((b >> 3) & 7U);
    m->rm  = (uint8_t)(b & 7U);
    if (m->mod == 3) {
        m->seg = 0;
        m->off = 0;
        return;
    }

    int def_seg = X86_SEG_DS;
    uint16_t off = 0;

    if (m->mod == 0 && m->rm == 6) {
        off = fetch16(cpu);
    } else {
        switch (m->rm) {
            case 0: off = (uint16_t)(cpu->regs[X86_REG_BX] + cpu->regs[X86_REG_SI]); break;
            case 1: off = (uint16_t)(cpu->regs[X86_REG_BX] + cpu->regs[X86_REG_DI]); break;
            case 2: off = (uint16_t)(cpu->regs[X86_REG_BP] + cpu->regs[X86_REG_SI]); def_seg = X86_SEG_SS; break;
            case 3: off = (uint16_t)(cpu->regs[X86_REG_BP] + cpu->regs[X86_REG_DI]); def_seg = X86_SEG_SS; break;
            case 4: off = cpu->regs[X86_REG_SI]; break;
            case 5: off = cpu->regs[X86_REG_DI]; break;
            case 6: off = cpu->regs[X86_REG_BP]; def_seg = X86_SEG_SS; break;
            case 7: off = cpu->regs[X86_REG_BX]; break;
        }
        if (m->mod == 1) {
            int8_t d8 = (int8_t)fetch8(cpu);
            off = (uint16_t)(off + (uint16_t)(int16_t)d8);
        } else if (m->mod == 2) {
            off = (uint16_t)(off + fetch16(cpu));
        }
    }

    m->seg = cpu->sregs[(seg_ovr >= 0) ? seg_ovr : def_seg];
    m->off = off;
}

static inline uint8_t rm_r8(x86_cpu_t *cpu, const modrm_t *m) {
    if (m->mod == 3) return get_r8(cpu, m->rm);
    return mem_r8(cpu, m->seg, m->off);
}

static inline void rm_w8(x86_cpu_t *cpu, const modrm_t *m, uint8_t val) {
    if (m->mod == 3) set_r8(cpu, m->rm, val);
    else mem_w8(cpu, m->seg, m->off, val);
}

static inline uint16_t rm_r16(x86_cpu_t *cpu, const modrm_t *m) {
    if (m->mod == 3) return cpu->regs[m->rm];
    return mem_r16(cpu, m->seg, m->off);
}

static inline void rm_w16(x86_cpu_t *cpu, const modrm_t *m, uint16_t val) {
    if (m->mod == 3) cpu->regs[m->rm] = val;
    else mem_w16(cpu, m->seg, m->off, val);
}

/* --- ALU Operations --- */

static inline uint8_t alu_add8(x86_cpu_t *cpu, uint8_t a, uint8_t b, uint8_t cin) {
    uint32_t res = (uint32_t)a + (uint32_t)b + (uint32_t)cin;
    uint8_t r8 = (uint8_t)res;
    set_szp8(cpu, r8);
    set_flag(cpu, X86_FLAG_CF, res > 0xFFU);
    set_flag(cpu, X86_FLAG_AF, ((a ^ b ^ r8) & 0x10U) != 0);
    set_flag(cpu, X86_FLAG_OF, ((~(a ^ b) & (a ^ r8)) & 0x80U) != 0);
    return r8;
}

static inline uint16_t alu_add16(x86_cpu_t *cpu, uint16_t a, uint16_t b, uint16_t cin) {
    uint32_t res = (uint32_t)a + (uint32_t)b + (uint32_t)cin;
    uint16_t r16 = (uint16_t)res;
    set_szp16(cpu, r16);
    set_flag(cpu, X86_FLAG_CF, res > 0xFFFFU);
    set_flag(cpu, X86_FLAG_AF, ((a ^ b ^ r16) & 0x10U) != 0);
    set_flag(cpu, X86_FLAG_OF, ((~(a ^ b) & (a ^ r16)) & 0x8000U) != 0);
    return r16;
}

static inline uint8_t alu_sub8(x86_cpu_t *cpu, uint8_t a, uint8_t b, uint8_t cin) {
    uint32_t res = (uint32_t)a - (uint32_t)b - (uint32_t)cin;
    uint8_t r8 = (uint8_t)res;
    set_szp8(cpu, r8);
    set_flag(cpu, X86_FLAG_CF, res > 0xFFU);
    set_flag(cpu, X86_FLAG_AF, ((a ^ b ^ r8) & 0x10U) != 0);
    set_flag(cpu, X86_FLAG_OF, (((a ^ b) & (a ^ r8)) & 0x80U) != 0);
    return r8;
}

static inline uint16_t alu_sub16(x86_cpu_t *cpu, uint16_t a, uint16_t b, uint16_t cin) {
    uint32_t res = (uint32_t)a - (uint32_t)b - (uint32_t)cin;
    uint16_t r16 = (uint16_t)res;
    set_szp16(cpu, r16);
    set_flag(cpu, X86_FLAG_CF, res > 0xFFFFU);
    set_flag(cpu, X86_FLAG_AF, ((a ^ b ^ r16) & 0x10U) != 0);
    set_flag(cpu, X86_FLAG_OF, (((a ^ b) & (a ^ r16)) & 0x8000U) != 0);
    return r16;
}

static inline uint8_t alu_logic8(x86_cpu_t *cpu, uint8_t r) {
    set_szp8(cpu, r);
    cpu->flags &= (uint16_t)~(X86_FLAG_CF | X86_FLAG_OF | X86_FLAG_AF);
    return r;
}

static inline uint16_t alu_logic16(x86_cpu_t *cpu, uint16_t r) {
    set_szp16(cpu, r);
    cpu->flags &= (uint16_t)~(X86_FLAG_CF | X86_FLAG_OF | X86_FLAG_AF);
    return r;
}

static uint8_t alu_op8(x86_cpu_t *cpu, int op, uint8_t a, uint8_t b, bool *writeback) {
    *writeback = true;
    switch (op & 7) {
        case 0: return alu_add8(cpu, a, b, 0);
        case 1: return alu_logic8(cpu, (uint8_t)(a | b));
        case 2: return alu_add8(cpu, a, b, (cpu->flags & X86_FLAG_CF) ? 1U : 0U);
        case 3: return alu_sub8(cpu, a, b, (cpu->flags & X86_FLAG_CF) ? 1U : 0U);
        case 4: return alu_logic8(cpu, (uint8_t)(a & b));
        case 5: return alu_sub8(cpu, a, b, 0);
        case 6: return alu_logic8(cpu, (uint8_t)(a ^ b));
        case 7: *writeback = false; return alu_sub8(cpu, a, b, 0);
    }
    return a;
}

static uint16_t alu_op16(x86_cpu_t *cpu, int op, uint16_t a, uint16_t b, bool *writeback) {
    *writeback = true;
    switch (op & 7) {
        case 0: return alu_add16(cpu, a, b, 0);
        case 1: return alu_logic16(cpu, (uint16_t)(a | b));
        case 2: return alu_add16(cpu, a, b, (cpu->flags & X86_FLAG_CF) ? 1U : 0U);
        case 3: return alu_sub16(cpu, a, b, (cpu->flags & X86_FLAG_CF) ? 1U : 0U);
        case 4: return alu_logic16(cpu, (uint16_t)(a & b));
        case 5: return alu_sub16(cpu, a, b, 0);
        case 6: return alu_logic16(cpu, (uint16_t)(a ^ b));
        case 7: *writeback = false; return alu_sub16(cpu, a, b, 0);
    }
    return a;
}

static inline uint8_t inc8(x86_cpu_t *cpu, uint8_t a) {
    uint8_t r = (uint8_t)(a + 1U);
    set_szp8(cpu, r);
    set_flag(cpu, X86_FLAG_AF, (r & 0x0FU) == 0);
    set_flag(cpu, X86_FLAG_OF, a == 0x7FU);
    return r;
}

static inline uint8_t dec8(x86_cpu_t *cpu, uint8_t a) {
    uint8_t r = (uint8_t)(a - 1U);
    set_szp8(cpu, r);
    set_flag(cpu, X86_FLAG_AF, (a & 0x0FU) == 0);
    set_flag(cpu, X86_FLAG_OF, a == 0x80U);
    return r;
}

static inline uint16_t inc16(x86_cpu_t *cpu, uint16_t a) {
    uint16_t r = (uint16_t)(a + 1U);
    set_szp16(cpu, r);
    set_flag(cpu, X86_FLAG_AF, (r & 0x000FU) == 0);
    set_flag(cpu, X86_FLAG_OF, a == 0x7FFFU);
    return r;
}

static inline uint16_t dec16(x86_cpu_t *cpu, uint16_t a) {
    uint16_t r = (uint16_t)(a - 1U);
    set_szp16(cpu, r);
    set_flag(cpu, X86_FLAG_AF, (a & 0x000FU) == 0);
    set_flag(cpu, X86_FLAG_OF, a == 0x8000U);
    return r;
}

/* --- Shift / Rotate Operations (80186/80286 mask count & 0x1F) --- */

static uint8_t shift8(x86_cpu_t *cpu, int op, uint8_t val, uint8_t cnt) {
    cnt &= 0x1FU;
    if (cnt == 0) return val;

    bool cf = (cpu->flags & X86_FLAG_CF) != 0;
    uint8_t orig = val;

    switch (op & 7) {
        case 0: /* ROL */
            for (uint8_t i = 0; i < cnt; i++) {
                cf = (val & 0x80U) != 0;
                val = (uint8_t)((val << 1) | (cf ? 1U : 0U));
            }
            set_flag(cpu, X86_FLAG_CF, cf);
            if (cnt == 1) set_flag(cpu, X86_FLAG_OF, ((val >> 7) ^ (cf ? 1U : 0U)) != 0);
            break;
        case 1: /* ROR */
            for (uint8_t i = 0; i < cnt; i++) {
                cf = (val & 1U) != 0;
                val = (uint8_t)((val >> 1) | (cf ? 0x80U : 0U));
            }
            set_flag(cpu, X86_FLAG_CF, cf);
            if (cnt == 1) set_flag(cpu, X86_FLAG_OF, (((val >> 7) ^ (val >> 6)) & 1U) != 0);
            break;
        case 2: /* RCL */
            for (uint8_t i = 0; i < cnt; i++) {
                bool new_cf = (val & 0x80U) != 0;
                val = (uint8_t)((val << 1) | (cf ? 1U : 0U));
                cf = new_cf;
            }
            set_flag(cpu, X86_FLAG_CF, cf);
            if (cnt == 1) set_flag(cpu, X86_FLAG_OF, ((val >> 7) ^ (cf ? 1U : 0U)) != 0);
            break;
        case 3: /* RCR */
            if (cnt == 1) set_flag(cpu, X86_FLAG_OF, ((val >> 7) ^ (cf ? 1U : 0U)) != 0);
            for (uint8_t i = 0; i < cnt; i++) {
                bool new_cf = (val & 1U) != 0;
                val = (uint8_t)((val >> 1) | (cf ? 0x80U : 0U));
                cf = new_cf;
            }
            set_flag(cpu, X86_FLAG_CF, cf);
            break;
        case 4: /* SHL / SAL */
        case 6:
            for (uint8_t i = 0; i < cnt; i++) {
                cf = (val & 0x80U) != 0;
                val = (uint8_t)(val << 1);
            }
            set_szp8(cpu, val);
            set_flag(cpu, X86_FLAG_CF, cf);
            if (cnt == 1) set_flag(cpu, X86_FLAG_OF, ((val >> 7) ^ (cf ? 1U : 0U)) != 0);
            break;
        case 5: /* SHR */
            for (uint8_t i = 0; i < cnt; i++) {
                cf = (val & 1U) != 0;
                val = (uint8_t)(val >> 1);
            }
            set_szp8(cpu, val);
            set_flag(cpu, X86_FLAG_CF, cf);
            if (cnt == 1) set_flag(cpu, X86_FLAG_OF, (orig & 0x80U) != 0);
            break;
        case 7: /* SAR */
            for (uint8_t i = 0; i < cnt; i++) {
                cf = (val & 1U) != 0;
                val = (uint8_t)((int8_t)val >> 1);
            }
            set_szp8(cpu, val);
            set_flag(cpu, X86_FLAG_CF, cf);
            if (cnt == 1) set_flag(cpu, X86_FLAG_OF, false);
            break;
    }
    return val;
}

static uint16_t shift16(x86_cpu_t *cpu, int op, uint16_t val, uint8_t cnt) {
    cnt &= 0x1FU;
    if (cnt == 0) return val;

    bool cf = (cpu->flags & X86_FLAG_CF) != 0;
    uint16_t orig = val;

    switch (op & 7) {
        case 0: /* ROL */
            for (uint8_t i = 0; i < cnt; i++) {
                cf = (val & 0x8000U) != 0;
                val = (uint16_t)((val << 1) | (cf ? 1U : 0U));
            }
            set_flag(cpu, X86_FLAG_CF, cf);
            if (cnt == 1) set_flag(cpu, X86_FLAG_OF, ((val >> 15) ^ (cf ? 1U : 0U)) != 0);
            break;
        case 1: /* ROR */
            for (uint8_t i = 0; i < cnt; i++) {
                cf = (val & 1U) != 0;
                val = (uint16_t)((val >> 1) | (cf ? 0x8000U : 0U));
            }
            set_flag(cpu, X86_FLAG_CF, cf);
            if (cnt == 1) set_flag(cpu, X86_FLAG_OF, (((val >> 15) ^ (val >> 14)) & 1U) != 0);
            break;
        case 2: /* RCL */
            for (uint8_t i = 0; i < cnt; i++) {
                bool new_cf = (val & 0x8000U) != 0;
                val = (uint16_t)((val << 1) | (cf ? 1U : 0U));
                cf = new_cf;
            }
            set_flag(cpu, X86_FLAG_CF, cf);
            if (cnt == 1) set_flag(cpu, X86_FLAG_OF, ((val >> 15) ^ (cf ? 1U : 0U)) != 0);
            break;
        case 3: /* RCR */
            if (cnt == 1) set_flag(cpu, X86_FLAG_OF, ((val >> 15) ^ (cf ? 1U : 0U)) != 0);
            for (uint8_t i = 0; i < cnt; i++) {
                bool new_cf = (val & 1U) != 0;
                val = (uint16_t)((val >> 1) | (cf ? 0x8000U : 0U));
                cf = new_cf;
            }
            set_flag(cpu, X86_FLAG_CF, cf);
            break;
        case 4: /* SHL / SAL */
        case 6:
            for (uint8_t i = 0; i < cnt; i++) {
                cf = (val & 0x8000U) != 0;
                val = (uint16_t)(val << 1);
            }
            set_szp16(cpu, val);
            set_flag(cpu, X86_FLAG_CF, cf);
            if (cnt == 1) set_flag(cpu, X86_FLAG_OF, ((val >> 15) ^ (cf ? 1U : 0U)) != 0);
            break;
        case 5: /* SHR */
            for (uint8_t i = 0; i < cnt; i++) {
                cf = (val & 1U) != 0;
                val = (uint16_t)(val >> 1);
            }
            set_szp16(cpu, val);
            set_flag(cpu, X86_FLAG_CF, cf);
            if (cnt == 1) set_flag(cpu, X86_FLAG_OF, (orig & 0x8000U) != 0);
            break;
        case 7: /* SAR */
            for (uint8_t i = 0; i < cnt; i++) {
                cf = (val & 1U) != 0;
                val = (uint16_t)((int16_t)val >> 1);
            }
            set_szp16(cpu, val);
            set_flag(cpu, X86_FLAG_CF, cf);
            if (cnt == 1) set_flag(cpu, X86_FLAG_OF, false);
            break;
    }
    return val;
}

/* --- Condition Code Evaluation --- */

static inline bool eval_jcc(const x86_cpu_t *cpu, uint8_t cc) {
    uint16_t f = cpu->flags;
    bool cf = (f & X86_FLAG_CF) != 0;
    bool pf = (f & X86_FLAG_PF) != 0;
    bool zf = (f & X86_FLAG_ZF) != 0;
    bool sf = (f & X86_FLAG_SF) != 0;
    bool of = (f & X86_FLAG_OF) != 0;
    switch (cc & 0x0FU) {
        case 0x0: return of;
        case 0x1: return !of;
        case 0x2: return cf;
        case 0x3: return !cf;
        case 0x4: return zf;
        case 0x5: return !zf;
        case 0x6: return cf || zf;
        case 0x7: return !cf && !zf;
        case 0x8: return sf;
        case 0x9: return !sf;
        case 0xA: return pf;
        case 0xB: return !pf;
        case 0xC: return sf != of;
        case 0xD: return sf == of;
        case 0xE: return zf || (sf != of);
        case 0xF: return !zf && (sf == of);
    }
    return false;
}

/* ============================================================================
 * Intel 80287 FPU (Opcodes 0xD8..0xDF)
 * ============================================================================ */

static void fpu_init_state(x87_fpu_t *fpu) {
    bool present = fpu->present;
    uint64_t op_count = fpu->op_count;
    memset(fpu, 0, sizeof(*fpu));
    fpu->present = present;
    fpu->cw = 0x037FU;
    fpu->sw = 0x0000U;
    fpu->tw = 0xFFFFU;
    fpu->op_count = op_count;
}

static inline int fpu_top(const x87_fpu_t *fpu) {
    return (int)((fpu->sw >> 11) & 7U);
}

static inline void fpu_set_top(x87_fpu_t *fpu, int top) {
    fpu->sw = (uint16_t)((fpu->sw & ~0x3800U) | (((uint16_t)(top & 7)) << 11));
}

static inline int fpu_idx(const x87_fpu_t *fpu, int i) {
    return (fpu_top(fpu) + i) & 7;
}

static inline uint16_t fpu_classify_tag(double v) {
    if (isnan(v) || isinf(v)) return 2U;
    if (v == 0.0) return 1U;
    return 0U;
}

static inline void fpu_set_tag(x87_fpu_t *fpu, int phys, uint16_t tag) {
    int shift = (phys & 7) * 2;
    fpu->tw = (uint16_t)((fpu->tw & ~(3U << shift)) | ((tag & 3U) << shift));
}

static inline uint16_t fpu_get_tag(const x87_fpu_t *fpu, int phys) {
    return (uint16_t)((fpu->tw >> ((phys & 7) * 2)) & 3U);
}

static inline void fpu_push(x87_fpu_t *fpu, double v) {
    int top = (fpu_top(fpu) - 1) & 7;
    fpu_set_top(fpu, top);
    fpu->st[top] = v;
    fpu_set_tag(fpu, top, fpu_classify_tag(v));
}

static inline void fpu_pop(x87_fpu_t *fpu) {
    int top = fpu_top(fpu);
    fpu_set_tag(fpu, top, 3U);
    fpu_set_top(fpu, (top + 1) & 7);
}

static inline void fpu_set_cc(x87_fpu_t *fpu, int c3, int c2, int c1, int c0) {
    fpu->sw &= (uint16_t)~0x4700U;
    if (c0) fpu->sw |= 0x0100U;
    if (c1) fpu->sw |= 0x0200U;
    if (c2) fpu->sw |= 0x0400U;
    if (c3) fpu->sw |= 0x4000U;
}

static void fpu_compare(x87_fpu_t *fpu, double a, double b) {
    if (isnan(a) || isnan(b)) {
        fpu_set_cc(fpu, 1, 1, 0, 1);
    } else if (a > b) {
        fpu_set_cc(fpu, 0, 0, 0, 0);
    } else if (a < b) {
        fpu_set_cc(fpu, 0, 0, 0, 1);
    } else {
        fpu_set_cc(fpu, 1, 0, 0, 0);
    }
}

static double fpu_round_val(const x87_fpu_t *fpu, double v) {
    if (isnan(v) || isinf(v)) return v;
    switch ((fpu->cw >> 10) & 3U) {
        case 0: return nearbyint(v);
        case 1: return floor(v);
        case 2: return ceil(v);
        case 3: return trunc(v);
    }
    return nearbyint(v);
}

/* FPU memory operand helpers */
static uint32_t mem_r32(x86_cpu_t *cpu, uint16_t seg, uint16_t off) {
    uint32_t lo = mem_r16(cpu, seg, off);
    uint32_t hi = mem_r16(cpu, seg, (uint16_t)(off + 2U));
    return lo | (hi << 16);
}

static void mem_w32(x86_cpu_t *cpu, uint16_t seg, uint16_t off, uint32_t v) {
    mem_w16(cpu, seg, off, (uint16_t)(v & 0xFFFFU));
    mem_w16(cpu, seg, (uint16_t)(off + 2U), (uint16_t)(v >> 16));
}

static uint64_t mem_r64(x86_cpu_t *cpu, uint16_t seg, uint16_t off) {
    uint64_t lo = mem_r32(cpu, seg, off);
    uint64_t hi = mem_r32(cpu, seg, (uint16_t)(off + 4U));
    return lo | (hi << 32);
}

static void mem_w64(x86_cpu_t *cpu, uint16_t seg, uint16_t off, uint64_t v) {
    mem_w32(cpu, seg, off, (uint32_t)(v & 0xFFFFFFFFU));
    mem_w32(cpu, seg, (uint16_t)(off + 4U), (uint32_t)(v >> 32));
}

static double fpu_read_f32(x86_cpu_t *cpu, uint16_t seg, uint16_t off) {
    uint32_t bits = mem_r32(cpu, seg, off);
    float f;
    memcpy(&f, &bits, sizeof(f));
    return (double)f;
}

static void fpu_write_f32(x86_cpu_t *cpu, uint16_t seg, uint16_t off, double v) {
    float f = (float)v;
    uint32_t bits;
    memcpy(&bits, &f, sizeof(bits));
    mem_w32(cpu, seg, off, bits);
}

static double fpu_read_f64(x86_cpu_t *cpu, uint16_t seg, uint16_t off) {
    uint64_t bits = mem_r64(cpu, seg, off);
    double d;
    memcpy(&d, &bits, sizeof(d));
    return d;
}

static void fpu_write_f64(x86_cpu_t *cpu, uint16_t seg, uint16_t off, double v) {
    uint64_t bits;
    memcpy(&bits, &v, sizeof(bits));
    mem_w64(cpu, seg, off, bits);
}

static double fpu_read_f80(x86_cpu_t *cpu, uint16_t seg, uint16_t off) {
    uint64_t sig = mem_r64(cpu, seg, off);
    uint16_t es  = mem_r16(cpu, seg, (uint16_t)(off + 8U));
    bool sign = (es & 0x8000U) != 0;
    int exp   = (int)(es & 0x7FFFU);
    if (exp == 0 && sig == 0) {
        return sign ? -0.0 : 0.0;
    }
    if (exp == 0x7FFF) {
        if ((sig & 0x7FFFFFFFFFFFFFFFULL) == 0)
            return sign ? -INFINITY : INFINITY;
        return NAN;
    }
    int unbiased = (exp == 0) ? (1 - 16383) : (exp - 16383);
    double val = ldexp((double)sig, unbiased - 63);
    return sign ? -val : val;
}

static void fpu_write_f80(x86_cpu_t *cpu, uint16_t seg, uint16_t off, double v) {
    uint64_t sig = 0;
    uint16_t es  = 0;
    bool sign = signbit(v) != 0;

    if (isnan(v)) {
        sig = 0xC000000000000000ULL;
        es  = 0x7FFFU;
    } else if (isinf(v)) {
        sig = 0x8000000000000000ULL;
        es  = (uint16_t)(0x7FFFU | (sign ? 0x8000U : 0U));
    } else if (v == 0.0) {
        sig = 0;
        es  = sign ? 0x8000U : 0x0000U;
    } else {
        int e = 0;
        double m = frexp(fabs(v), &e); /* m in [0.5, 1.0) */
        uint64_t mant53 = (uint64_t)ldexp(m, 53);
        sig = mant53 << 11;
        int exp80 = (e - 1) + 16383;
        if (exp80 < 0) exp80 = 0;
        if (exp80 > 0x7FFE) exp80 = 0x7FFE;
        es = (uint16_t)((uint16_t)exp80 | (sign ? 0x8000U : 0U));
    }
    mem_w64(cpu, seg, off, sig);
    mem_w16(cpu, seg, (uint16_t)(off + 8U), es);
}

static double fpu_read_bcd80(x86_cpu_t *cpu, uint16_t seg, uint16_t off) {
    uint64_t acc = 0;
    uint64_t mul = 1;
    for (int i = 0; i < 9; i++) {
        uint8_t b = mem_r8(cpu, seg, (uint16_t)(off + i));
        acc += (uint64_t)(b & 0x0FU) * mul;
        mul *= 10ULL;
        acc += (uint64_t)((b >> 4) & 0x0FU) * mul;
        mul *= 10ULL;
    }
    uint8_t sign_byte = mem_r8(cpu, seg, (uint16_t)(off + 9U));
    double d = (double)acc;
    return (sign_byte & 0x80U) ? -d : d;
}

static void fpu_write_bcd80(x86_cpu_t *cpu, uint16_t seg, uint16_t off, double v) {
    double rv = fpu_round_val(&cpu->fpu, v);
    bool neg = rv < 0.0;
    uint64_t acc = (uint64_t)fabs(rv);
    for (int i = 0; i < 9; i++) {
        uint8_t d0 = (uint8_t)(acc % 10ULL); acc /= 10ULL;
        uint8_t d1 = (uint8_t)(acc % 10ULL); acc /= 10ULL;
        mem_w8(cpu, seg, (uint16_t)(off + i), (uint8_t)(d0 | (d1 << 4)));
    }
    mem_w8(cpu, seg, (uint16_t)(off + 9U), neg ? 0x80U : 0x00U);
}

static void fpu_store_env(x86_cpu_t *cpu, uint16_t seg, uint16_t off) {
    x87_fpu_t *fpu = &cpu->fpu;
    mem_w16(cpu, seg, (uint16_t)(off + 0U),  fpu->cw);
    mem_w16(cpu, seg, (uint16_t)(off + 2U),  fpu->sw);
    mem_w16(cpu, seg, (uint16_t)(off + 4U),  fpu->tw);
    mem_w16(cpu, seg, (uint16_t)(off + 6U),  (uint16_t)(fpu->fip & 0xFFFFU));
    mem_w16(cpu, seg, (uint16_t)(off + 8U),  (uint16_t)(((fpu->fip >> 4) & 0xF000U) | (fpu->fop & 0x07FFU)));
    mem_w16(cpu, seg, (uint16_t)(off + 10U), (uint16_t)(fpu->fdp & 0xFFFFU));
    mem_w16(cpu, seg, (uint16_t)(off + 12U), (uint16_t)((fpu->fdp >> 4) & 0xF000U));
}

static void fpu_load_env(x86_cpu_t *cpu, uint16_t seg, uint16_t off) {
    x87_fpu_t *fpu = &cpu->fpu;
    fpu->cw = mem_r16(cpu, seg, (uint16_t)(off + 0U));
    fpu->sw = mem_r16(cpu, seg, (uint16_t)(off + 2U));
    fpu->tw = mem_r16(cpu, seg, (uint16_t)(off + 4U));
    uint16_t ip_lo = mem_r16(cpu, seg, (uint16_t)(off + 6U));
    uint16_t ip_op = mem_r16(cpu, seg, (uint16_t)(off + 8U));
    uint16_t dp_lo = mem_r16(cpu, seg, (uint16_t)(off + 10U));
    uint16_t dp_hi = mem_r16(cpu, seg, (uint16_t)(off + 12U));
    fpu->fip = ((uint32_t)(ip_op & 0xF000U) << 4) | ip_lo;
    fpu->fop = ip_op & 0x07FFU;
    fpu->fdp = ((uint32_t)(dp_hi & 0xF000U) << 4) | dp_lo;
}

static void fpu_arith(x87_fpu_t *fpu, int op, double src) {
    int t = fpu_top(fpu);
    switch (op & 7) {
        case 0: fpu->st[t] = fpu->st[t] + src; break;
        case 1: fpu->st[t] = fpu->st[t] * src; break;
        case 2: fpu_compare(fpu, fpu->st[t], src); break;
        case 3: fpu_compare(fpu, fpu->st[t], src); fpu_pop(fpu); break;
        case 4: fpu->st[t] = fpu->st[t] - src; break;
        case 5: fpu->st[t] = src - fpu->st[t]; break;
        case 6: fpu->st[t] = fpu->st[t] / src; break;
        case 7: fpu->st[t] = src / fpu->st[t]; break;
    }
    if ((op & 7) != 2 && (op & 7) != 3) {
        fpu_set_tag(fpu, t, fpu_classify_tag(fpu->st[t]));
    }
}

static int exec_fpu(x86_cpu_t *cpu, uint8_t esc, int seg_ovr, uint32_t insn_phys) {
    modrm_t m;
    decode_modrm(cpu, seg_ovr, &m);
    uint8_t modrm_byte = (uint8_t)((m.mod << 6) | (m.reg << 3) | m.rm);

    x87_fpu_t *fpu = &cpu->fpu;
    if (!fpu->present) {
        if (esc == 0xDFU && modrm_byte == 0xE0U) {
            cpu->regs[X86_REG_AX] = 0xFFFFU;
        }
        return 4;
    }

    fpu->op_count++;
    bool is_ctrl = (esc == 0xD9U && m.mod != 3 && (m.reg == 4 || m.reg == 5 || m.reg == 6 || m.reg == 7))
                || (esc == 0xDBU && m.mod == 3 && (modrm_byte == 0xE2U || modrm_byte == 0xE3U))
                || (esc == 0xDDU && m.mod != 3 && (m.reg == 4 || m.reg == 6 || m.reg == 7))
                || (esc == 0xDFU && modrm_byte == 0xE0U);
    if (!is_ctrl) {
        fpu->fip = insn_phys;
        fpu->fop = (uint16_t)(((uint16_t)(esc & 7U) << 8) | modrm_byte);
        if (m.mod != 3) {
            fpu->fdp = x86_phys(m.seg, m.off);
        }
    }

    int t0 = fpu_top(fpu);
    int ti = fpu_idx(fpu, m.rm);

    switch (esc) {
        case 0xD8U:
            if (m.mod != 3) {
                fpu_arith(fpu, m.reg, fpu_read_f32(cpu, m.seg, m.off));
            } else {
                fpu_arith(fpu, m.reg, fpu->st[ti]);
            }
            return 20;

        case 0xD9U:
            if (m.mod != 3) {
                switch (m.reg) {
                    case 0: fpu_push(fpu, fpu_read_f32(cpu, m.seg, m.off)); break;
                    case 2: fpu_write_f32(cpu, m.seg, m.off, fpu->st[t0]); break;
                    case 3: fpu_write_f32(cpu, m.seg, m.off, fpu->st[t0]); fpu_pop(fpu); break;
                    case 4: fpu_load_env(cpu, m.seg, m.off); break;
                    case 5: fpu->cw = mem_r16(cpu, m.seg, m.off); break;
                    case 6: fpu_store_env(cpu, m.seg, m.off); break;
                    case 7: mem_w16(cpu, m.seg, m.off, fpu->cw); break;
                    default: break;
                }
            } else {
                switch (modrm_byte) {
                    case 0xC0: case 0xC1: case 0xC2: case 0xC3:
                    case 0xC4: case 0xC5: case 0xC6: case 0xC7:
                        fpu_push(fpu, fpu->st[ti]);
                        break;
                    case 0xC8: case 0xC9: case 0xCA: case 0xCB:
                    case 0xCC: case 0xCD: case 0xCE: case 0xCF: {
                        double tmp = fpu->st[t0];
                        fpu->st[t0] = fpu->st[ti];
                        fpu->st[ti] = tmp;
                        uint16_t tg0 = fpu_get_tag(fpu, t0);
                        uint16_t tgi = fpu_get_tag(fpu, ti);
                        fpu_set_tag(fpu, t0, tgi);
                        fpu_set_tag(fpu, ti, tg0);
                        break;
                    }
                    case 0xD0: /* FNOP */ break;
                    case 0xE0: /* FCHS */
                        fpu->st[t0] = -fpu->st[t0];
                        break;
                    case 0xE1: /* FABS */
                        fpu->st[t0] = fabs(fpu->st[t0]);
                        break;
                    case 0xE4: /* FTST */
                        fpu_compare(fpu, fpu->st[t0], 0.0);
                        break;
                    case 0xE5: /* FXAM */ {
                        double v = fpu->st[t0];
                        int c1 = signbit(v) ? 1 : 0;
                        if (fpu_get_tag(fpu, t0) == 3U) {
                            fpu_set_cc(fpu, 1, 0, c1, 1); /* Empty */
                        } else if (isnan(v)) {
                            fpu_set_cc(fpu, 0, 0, c1, 1); /* NaN */
                        } else if (isinf(v)) {
                            fpu_set_cc(fpu, 0, 1, c1, 1); /* Inf */
                        } else if (v == 0.0) {
                            fpu_set_cc(fpu, 1, 0, c1, 0); /* Zero */
                        } else {
                            fpu_set_cc(fpu, 0, 1, c1, 0); /* Normal */
                        }
                        break;
                    }
                    case 0xE8: fpu_push(fpu, 1.0); break;                         /* FLD1 */
                    case 0xE9: fpu_push(fpu, 3.32192809488736234787); break;      /* FLDL2T */
                    case 0xEA: fpu_push(fpu, 1.44269504088896340736); break;      /* FLDL2E */
                    case 0xEB: fpu_push(fpu, M_PI); break;                        /* FLDPI */
                    case 0xEC: fpu_push(fpu, 0.30102999566398119521); break;      /* FLDLG2 */
                    case 0xED: fpu_push(fpu, 0.69314718055994530942); break;      /* FLDLN2 */
                    case 0xEE: fpu_push(fpu, 0.0); break;                         /* FLDZ */
                    case 0xF0: /* F2XM1 */
                        fpu->st[t0] = exp2(fpu->st[t0]) - 1.0;
                        fpu_set_tag(fpu, t0, fpu_classify_tag(fpu->st[t0]));
                        break;
                    case 0xF1: /* FYL2X */ {
                        int t1 = fpu_idx(fpu, 1);
                        fpu->st[t1] = fpu->st[t1] * log2(fpu->st[t0]);
                        fpu_set_tag(fpu, t1, fpu_classify_tag(fpu->st[t1]));
                        fpu_pop(fpu);
                        break;
                    }
                    case 0xF2: /* FPTAN */
                        fpu->st[t0] = tan(fpu->st[t0]);
                        fpu_set_tag(fpu, t0, fpu_classify_tag(fpu->st[t0]));
                        fpu_push(fpu, 1.0);
                        fpu->sw &= (uint16_t)~0x0400U; /* C2 = 0 */
                        break;
                    case 0xF3: /* FPATAN */ {
                        int t1 = fpu_idx(fpu, 1);
                        fpu->st[t1] = atan2(fpu->st[t1], fpu->st[t0]);
                        fpu_set_tag(fpu, t1, fpu_classify_tag(fpu->st[t1]));
                        fpu_pop(fpu);
                        break;
                    }
                    case 0xF4: /* FXTRACT */ {
                        double v = fpu->st[t0];
                        if (v == 0.0) {
                            fpu->st[t0] = -INFINITY;
                            fpu_set_tag(fpu, t0, 2U);
                            fpu_push(fpu, v);
                        } else {
                            int e = 0;
                            double m2 = frexp(v, &e);
                            fpu->st[t0] = (double)(e - 1);
                            fpu_set_tag(fpu, t0, fpu_classify_tag(fpu->st[t0]));
                            fpu_push(fpu, m2 * 2.0);
                        }
                        break;
                    }
                    case 0xF5: /* FPREM1 */
                    case 0xF8: /* FPREM */ {
                        int t1 = fpu_idx(fpu, 1);
                        double a = fpu->st[t0];
                        double b = fpu->st[t1];
                        double q = (modrm_byte == 0xF5) ? nearbyint(a / b) : trunc(a / b);
                        fpu->st[t0] = a - q * b;
                        fpu_set_tag(fpu, t0, fpu_classify_tag(fpu->st[t0]));
                        int64_t qi = (int64_t)fabs(q);
                        fpu_set_cc(fpu, (int)((qi >> 1) & 1), 0, (int)(qi & 1), (int)((qi >> 2) & 1));
                        break;
                    }
                    case 0xF6: /* FDECSTP */
                        fpu_set_top(fpu, (t0 - 1) & 7);
                        fpu->sw &= (uint16_t)~0x0200U;
                        break;
                    case 0xF7: /* FINCSTP */
                        fpu_set_top(fpu, (t0 + 1) & 7);
                        fpu->sw &= (uint16_t)~0x0200U;
                        break;
                    case 0xF9: /* FYL2XP1 */ {
                        int t1 = fpu_idx(fpu, 1);
                        fpu->st[t1] = fpu->st[t1] * log2(fpu->st[t0] + 1.0);
                        fpu_set_tag(fpu, t1, fpu_classify_tag(fpu->st[t1]));
                        fpu_pop(fpu);
                        break;
                    }
                    case 0xFA: /* FSQRT */
                        fpu->st[t0] = sqrt(fpu->st[t0]);
                        fpu_set_tag(fpu, t0, fpu_classify_tag(fpu->st[t0]));
                        break;
                    case 0xFB: /* FSINCOS */ {
                        double a = fpu->st[t0];
                        fpu->st[t0] = sin(a);
                        fpu_set_tag(fpu, t0, fpu_classify_tag(fpu->st[t0]));
                        fpu_push(fpu, cos(a));
                        fpu->sw &= (uint16_t)~0x0400U;
                        break;
                    }
                    case 0xFC: /* FRNDINT */
                        fpu->st[t0] = fpu_round_val(fpu, fpu->st[t0]);
                        fpu_set_tag(fpu, t0, fpu_classify_tag(fpu->st[t0]));
                        break;
                    case 0xFD: /* FSCALE */ {
                        int t1 = fpu_idx(fpu, 1);
                        int sc = (int)trunc(fpu->st[t1]);
                        fpu->st[t0] = ldexp(fpu->st[t0], sc);
                        fpu_set_tag(fpu, t0, fpu_classify_tag(fpu->st[t0]));
                        break;
                    }
                    case 0xFE: /* FSIN */
                        fpu->st[t0] = sin(fpu->st[t0]);
                        fpu_set_tag(fpu, t0, fpu_classify_tag(fpu->st[t0]));
                        fpu->sw &= (uint16_t)~0x0400U;
                        break;
                    case 0xFF: /* FCOS */
                        fpu->st[t0] = cos(fpu->st[t0]);
                        fpu_set_tag(fpu, t0, fpu_classify_tag(fpu->st[t0]));
                        fpu->sw &= (uint16_t)~0x0400U;
                        break;
                    default: break;
                }
            }
            return 24;

        case 0xDAU:
            if (m.mod != 3) {
                int32_t iv = (int32_t)mem_r32(cpu, m.seg, m.off);
                fpu_arith(fpu, m.reg, (double)iv);
            } else if (modrm_byte == 0xE9U) { /* FUCOMPP */
                fpu_compare(fpu, fpu->st[t0], fpu->st[fpu_idx(fpu, 1)]);
                fpu_pop(fpu);
                fpu_pop(fpu);
            }
            return 24;

        case 0xDBU:
            if (m.mod != 3) {
                switch (m.reg) {
                    case 0: { /* FILD m32int */
                        int32_t iv = (int32_t)mem_r32(cpu, m.seg, m.off);
                        fpu_push(fpu, (double)iv);
                        break;
                    }
                    case 2: { /* FIST m32int */
                        int32_t iv = (int32_t)fpu_round_val(fpu, fpu->st[t0]);
                        mem_w32(cpu, m.seg, m.off, (uint32_t)iv);
                        break;
                    }
                    case 3: { /* FISTP m32int */
                        int32_t iv = (int32_t)fpu_round_val(fpu, fpu->st[t0]);
                        mem_w32(cpu, m.seg, m.off, (uint32_t)iv);
                        fpu_pop(fpu);
                        break;
                    }
                    case 5: /* FLD m80fp */
                        fpu_push(fpu, fpu_read_f80(cpu, m.seg, m.off));
                        break;
                    case 7: /* FSTP m80fp */
                        fpu_write_f80(cpu, m.seg, m.off, fpu->st[t0]);
                        fpu_pop(fpu);
                        break;
                    default: break;
                }
            } else {
                switch (modrm_byte) {
                    case 0xE0: /* FNENI */
                    case 0xE1: /* FNDISI */
                    case 0xE4: /* FNSETPM */
                        break;
                    case 0xE2: /* FNCLEX */
                        fpu->sw &= (uint16_t)~0x80FFU;
                        break;
                    case 0xE3: /* FNINIT */
                        fpu_init_state(fpu);
                        break;
                    default: break;
                }
            }
            return 24;

        case 0xDCU:
            if (m.mod != 3) {
                fpu_arith(fpu, m.reg, fpu_read_f64(cpu, m.seg, m.off));
            } else {
                switch (m.reg) {
                    case 0: fpu->st[ti] = fpu->st[ti] + fpu->st[t0]; break;
                    case 1: fpu->st[ti] = fpu->st[ti] * fpu->st[t0]; break;
                    case 2: fpu_compare(fpu, fpu->st[t0], fpu->st[ti]); break;
                    case 3: fpu_compare(fpu, fpu->st[t0], fpu->st[ti]); fpu_pop(fpu); break;
                    case 4: fpu->st[ti] = fpu->st[t0] - fpu->st[ti]; break; /* FSUBR */
                    case 5: fpu->st[ti] = fpu->st[ti] - fpu->st[t0]; break; /* FSUB */
                    case 6: fpu->st[ti] = fpu->st[t0] / fpu->st[ti]; break; /* FDIVR */
                    case 7: fpu->st[ti] = fpu->st[ti] / fpu->st[t0]; break; /* FDIV */
                }
                if (m.reg != 2 && m.reg != 3) {
                    fpu_set_tag(fpu, ti, fpu_classify_tag(fpu->st[ti]));
                }
            }
            return 24;

        case 0xDDU:
            if (m.mod != 3) {
                switch (m.reg) {
                    case 0: fpu_push(fpu, fpu_read_f64(cpu, m.seg, m.off)); break;
                    case 2: fpu_write_f64(cpu, m.seg, m.off, fpu->st[t0]); break;
                    case 3: fpu_write_f64(cpu, m.seg, m.off, fpu->st[t0]); fpu_pop(fpu); break;
                    case 4: /* FRSTOR (94-byte real mode) */
                        fpu_load_env(cpu, m.seg, m.off);
                        for (int i = 0; i < 8; i++) {
                            int pi = fpu_idx(fpu, i);
                            fpu->st[pi] = fpu_read_f80(cpu, m.seg, (uint16_t)(m.off + 14U + i * 10U));
                        }
                        break;
                    case 6: /* FNSAVE (94-byte real mode) */
                        fpu_store_env(cpu, m.seg, m.off);
                        for (int i = 0; i < 8; i++) {
                            int pi = fpu_idx(fpu, i);
                            fpu_write_f80(cpu, m.seg, (uint16_t)(m.off + 14U + i * 10U), fpu->st[pi]);
                        }
                        fpu_init_state(fpu);
                        break;
                    case 7: /* FNSTSW m16 */
                        mem_w16(cpu, m.seg, m.off, fpu->sw);
                        break;
                    default: break;
                }
            } else {
                switch (m.reg) {
                    case 0: /* FFREE ST(i) */
                        fpu_set_tag(fpu, ti, 3U);
                        break;
                    case 2: /* FST ST(i) */
                        fpu->st[ti] = fpu->st[t0];
                        fpu_set_tag(fpu, ti, fpu_classify_tag(fpu->st[ti]));
                        break;
                    case 3: /* FSTP ST(i) */
                        fpu->st[ti] = fpu->st[t0];
                        fpu_set_tag(fpu, ti, fpu_classify_tag(fpu->st[ti]));
                        fpu_pop(fpu);
                        break;
                    case 4: /* FUCOM ST(i) */
                        fpu_compare(fpu, fpu->st[t0], fpu->st[ti]);
                        break;
                    case 5: /* FUCOMP ST(i) */
                        fpu_compare(fpu, fpu->st[t0], fpu->st[ti]);
                        fpu_pop(fpu);
                        break;
                    default: break;
                }
            }
            return 24;

        case 0xDEU:
            if (m.mod != 3) {
                int16_t iv = (int16_t)mem_r16(cpu, m.seg, m.off);
                fpu_arith(fpu, m.reg, (double)iv);
            } else {
                switch (m.reg) {
                    case 0: fpu->st[ti] = fpu->st[ti] + fpu->st[t0]; fpu_set_tag(fpu, ti, fpu_classify_tag(fpu->st[ti])); fpu_pop(fpu); break;
                    case 1: fpu->st[ti] = fpu->st[ti] * fpu->st[t0]; fpu_set_tag(fpu, ti, fpu_classify_tag(fpu->st[ti])); fpu_pop(fpu); break;
                    case 2: fpu_compare(fpu, fpu->st[t0], fpu->st[ti]); fpu_pop(fpu); break;
                    case 3: /* FCOMPP (0xDE 0xD9) */
                        fpu_compare(fpu, fpu->st[t0], fpu->st[fpu_idx(fpu, 1)]);
                        fpu_pop(fpu);
                        fpu_pop(fpu);
                        break;
                    case 4: fpu->st[ti] = fpu->st[t0] - fpu->st[ti]; fpu_set_tag(fpu, ti, fpu_classify_tag(fpu->st[ti])); fpu_pop(fpu); break;
                    case 5: fpu->st[ti] = fpu->st[ti] - fpu->st[t0]; fpu_set_tag(fpu, ti, fpu_classify_tag(fpu->st[ti])); fpu_pop(fpu); break;
                    case 6: fpu->st[ti] = fpu->st[t0] / fpu->st[ti]; fpu_set_tag(fpu, ti, fpu_classify_tag(fpu->st[ti])); fpu_pop(fpu); break;
                    case 7: fpu->st[ti] = fpu->st[ti] / fpu->st[t0]; fpu_set_tag(fpu, ti, fpu_classify_tag(fpu->st[ti])); fpu_pop(fpu); break;
                }
            }
            return 24;

        case 0xDFU:
            if (m.mod != 3) {
                switch (m.reg) {
                    case 0: { /* FILD m16int */
                        int16_t iv = (int16_t)mem_r16(cpu, m.seg, m.off);
                        fpu_push(fpu, (double)iv);
                        break;
                    }
                    case 2: { /* FIST m16int */
                        int16_t iv = (int16_t)fpu_round_val(fpu, fpu->st[t0]);
                        mem_w16(cpu, m.seg, m.off, (uint16_t)iv);
                        break;
                    }
                    case 3: { /* FISTP m16int */
                        int16_t iv = (int16_t)fpu_round_val(fpu, fpu->st[t0]);
                        mem_w16(cpu, m.seg, m.off, (uint16_t)iv);
                        fpu_pop(fpu);
                        break;
                    }
                    case 4: /* FBLD m80bcd */
                        fpu_push(fpu, fpu_read_bcd80(cpu, m.seg, m.off));
                        break;
                    case 5: { /* FILD m64int */
                        int64_t iv = (int64_t)mem_r64(cpu, m.seg, m.off);
                        fpu_push(fpu, (double)iv);
                        break;
                    }
                    case 6: /* FBSTP m80bcd */
                        fpu_write_bcd80(cpu, m.seg, m.off, fpu->st[t0]);
                        fpu_pop(fpu);
                        break;
                    case 7: { /* FISTP m64int */
                        int64_t iv = (int64_t)fpu_round_val(fpu, fpu->st[t0]);
                        mem_w64(cpu, m.seg, m.off, (uint64_t)iv);
                        fpu_pop(fpu);
                        break;
                    }
                    default: break;
                }
            } else if (modrm_byte == 0xE0U) { /* FNSTSW AX */
                cpu->regs[X86_REG_AX] = fpu->sw;
            }
            return 24;
    }
    return 16;
}

/* ============================================================================
 * Public Lifecycle & Interrupt Functions
 * ============================================================================ */

void x86_init(x86_cpu_t *cpu, x86_model_t model, bool has_fpu, const char *name) {
    memset(cpu, 0, sizeof(*cpu));
    cpu->model = model;
    cpu->fpu.present = has_fpu;
    cpu->name = name ? name : "x86";
    x86_reset(cpu);
}

void x86_reset(x86_cpu_t *cpu) {
    memset(cpu->regs, 0, sizeof(cpu->regs));
    cpu->sregs[X86_SEG_ES] = 0x0000U;
    cpu->sregs[X86_SEG_CS] = 0xFFFFU;
    cpu->sregs[X86_SEG_SS] = 0x0000U;
    cpu->sregs[X86_SEG_DS] = 0x0000U;
    cpu->ip    = 0x0000U;
    cpu->flags = norm_flags(cpu, 0x0002U);
    cpu->msw   = (cpu->model == X86_MODEL_80286) ? 0xFFF0U : 0x0000U;

    cpu->halted      = false;
    cpu->inhibit_irq = false;
    cpu->nmi_pending = false;

    cpu->cycles         = 0;
    cpu->insn_count     = 0;
    cpu->irq_count      = 0;
    cpu->undef_op_count = 0;
    cpu->last_undef_pc  = 0;
    cpu->last_undef_op  = 0;

    fpu_init_state(&cpu->fpu);
}

void x86_trigger_nmi(x86_cpu_t *cpu) {
    cpu->nmi_pending = true;
}

void x86_raise_int(x86_cpu_t *cpu, uint8_t vec) {
    push16(cpu, cpu->flags);
    push16(cpu, cpu->sregs[X86_SEG_CS]);
    push16(cpu, cpu->ip);
    cpu->flags &= (uint16_t)~(X86_FLAG_IF | X86_FLAG_TF);
    uint16_t off = (uint16_t)((uint16_t)vec << 2);
    cpu->ip = mem_r16(cpu, 0x0000U, off);
    cpu->sregs[X86_SEG_CS] = mem_r16(cpu, 0x0000U, (uint16_t)(off + 2U));
    cpu->halted = false;
    cpu->irq_count++;
}

/* ============================================================================
 * Instruction Execution (x86_step)
 * ============================================================================ */

int x86_step(x86_cpu_t *cpu) {
    /* Check NMI */
    if (cpu->nmi_pending) {
        cpu->nmi_pending = false;
        cpu->halted = false;
        x86_raise_int(cpu, 2U);
        cpu->cycles += 30;
        return 30;
    }

    /* Check maskable IRQ */
    if ((cpu->flags & X86_FLAG_IF) && !cpu->inhibit_irq && cpu->irq_ack) {
        int vec = cpu->irq_ack(cpu->bus_ctx);
        if (vec >= 0) {
            cpu->halted = false;
            x86_raise_int(cpu, (uint8_t)vec);
            cpu->cycles += 30;
            return 30;
        }
    }

    if (cpu->halted) {
        cpu->cycles += 4;
        return 4;
    }

    cpu->inhibit_irq = false;
    bool trap_before = (cpu->flags & X86_FLAG_TF) != 0;

    uint16_t start_ip   = cpu->ip;
    uint32_t insn_phys  = x86_phys(cpu->sregs[X86_SEG_CS], start_ip);
    int      seg_ovr    = -1;
    int      rep        = 0; /* 0=none, 1=REPNE (0xF2), 2=REP/REPE (0xF3) */
    uint8_t  op         = 0;

    /* Prefix scan */
    for (int p = 0; p < 16; p++) {
        op = fetch8(cpu);
        switch (op) {
            case 0x26U: seg_ovr = X86_SEG_ES; continue;
            case 0x2EU: seg_ovr = X86_SEG_CS; continue;
            case 0x36U: seg_ovr = X86_SEG_SS; continue;
            case 0x3EU: seg_ovr = X86_SEG_DS; continue;
            case 0xF0U: /* LOCK */            continue;
            case 0xF2U: rep = 1;              continue;
            case 0xF3U: rep = 2;              continue;
            default: break;
        }
        break;
    }

    int cycles = 4;
    uint16_t src_seg = cpu->sregs[(seg_ovr >= 0) ? seg_ovr : X86_SEG_DS];

    switch (op) {
        /* --- ALU r/m, r and r, r/m and AL/AX, imm (0x00..0x3D) --- */
        case 0x00: case 0x08: case 0x10: case 0x18:
        case 0x20: case 0x28: case 0x30: case 0x38: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            bool wb;
            uint8_t r = alu_op8(cpu, op >> 3, rm_r8(cpu, &m), get_r8(cpu, m.reg), &wb);
            if (wb) rm_w8(cpu, &m, r);
            cycles = (m.mod == 3) ? 3 : 10;
            break;
        }
        case 0x01: case 0x09: case 0x11: case 0x19:
        case 0x21: case 0x29: case 0x31: case 0x39: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            bool wb;
            uint16_t r = alu_op16(cpu, op >> 3, rm_r16(cpu, &m), cpu->regs[m.reg], &wb);
            if (wb) rm_w16(cpu, &m, r);
            cycles = (m.mod == 3) ? 3 : 10;
            break;
        }
        case 0x02: case 0x0A: case 0x12: case 0x1A:
        case 0x22: case 0x2A: case 0x32: case 0x3A: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            bool wb;
            uint8_t r = alu_op8(cpu, op >> 3, get_r8(cpu, m.reg), rm_r8(cpu, &m), &wb);
            if (wb) set_r8(cpu, m.reg, r);
            cycles = (m.mod == 3) ? 3 : 8;
            break;
        }
        case 0x03: case 0x0B: case 0x13: case 0x1B:
        case 0x23: case 0x2B: case 0x33: case 0x3B: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            bool wb;
            uint16_t r = alu_op16(cpu, op >> 3, cpu->regs[m.reg], rm_r16(cpu, &m), &wb);
            if (wb) cpu->regs[m.reg] = r;
            cycles = (m.mod == 3) ? 3 : 8;
            break;
        }
        case 0x04: case 0x0C: case 0x14: case 0x1C:
        case 0x24: case 0x2C: case 0x34: case 0x3C: {
            uint8_t imm = fetch8(cpu);
            bool wb;
            uint8_t r = alu_op8(cpu, op >> 3, get_r8(cpu, 0), imm, &wb);
            if (wb) set_r8(cpu, 0, r);
            cycles = 3;
            break;
        }
        case 0x05: case 0x0D: case 0x15: case 0x1D:
        case 0x25: case 0x2D: case 0x35: case 0x3D: {
            uint16_t imm = fetch16(cpu);
            bool wb;
            uint16_t r = alu_op16(cpu, op >> 3, cpu->regs[X86_REG_AX], imm, &wb);
            if (wb) cpu->regs[X86_REG_AX] = r;
            cycles = 3;
            break;
        }

        /* --- Segment PUSH / POP --- */
        case 0x06: push16(cpu, cpu->sregs[X86_SEG_ES]); cycles = 8; break;
        case 0x07: cpu->sregs[X86_SEG_ES] = pop16(cpu); cycles = 8; break;
        case 0x0E: push16(cpu, cpu->sregs[X86_SEG_CS]); cycles = 8; break;
        case 0x16: push16(cpu, cpu->sregs[X86_SEG_SS]); cycles = 8; break;
        case 0x17: cpu->sregs[X86_SEG_SS] = pop16(cpu); cpu->inhibit_irq = true; cycles = 8; break;
        case 0x1E: push16(cpu, cpu->sregs[X86_SEG_DS]); cycles = 8; break;
        case 0x1F: cpu->sregs[X86_SEG_DS] = pop16(cpu); cycles = 8; break;

        /* --- 80286 Two-Byte Prefix 0x0F --- */
        case 0x0F: {
            uint8_t op2 = fetch8(cpu);
            switch (op2) {
                case 0x00: { /* SLDT/STR/LLDT/LTR/VERR/VERW real-mode stubs */
                    modrm_t m; decode_modrm(cpu, seg_ovr, &m);
                    if (m.reg == 0 || m.reg == 1) rm_w16(cpu, &m, 0);
                    cycles = 6;
                    break;
                }
                case 0x01: { /* SGDT/SIDT/LGDT/LIDT/SMSW/LMSW */
                    modrm_t m; decode_modrm(cpu, seg_ovr, &m);
                    switch (m.reg) {
                        case 0: /* SGDT */
                        case 1: /* SIDT */
                            if (m.mod != 3) {
                                mem_w16(cpu, m.seg, m.off, 0x03FFU);
                                mem_w16(cpu, m.seg, (uint16_t)(m.off + 2U), 0x0000U);
                                mem_w16(cpu, m.seg, (uint16_t)(m.off + 4U), 0x0000U);
                            }
                            break;
                        case 2: /* LGDT */
                        case 3: /* LIDT */
                            break;
                        case 4: /* SMSW */
                            rm_w16(cpu, &m, cpu->msw);
                            break;
                        case 6: /* LMSW */ {
                            uint16_t v = rm_r16(cpu, &m);
                            cpu->msw = (uint16_t)((cpu->msw & 0xFFF0U) | (v & 0x000FU));
                            break;
                        }
                        default: break;
                    }
                    cycles = 8;
                    break;
                }
                case 0x02: /* LAR */
                case 0x03: /* LSL */ {
                    modrm_t m; decode_modrm(cpu, seg_ovr, &m);
                    set_flag(cpu, X86_FLAG_ZF, false);
                    cycles = 8;
                    break;
                }
                case 0x06: /* CLTS */
                    cpu->msw &= (uint16_t)~0x0008U;
                    cycles = 4;
                    break;
                default:
                    cpu->undef_op_count++;
                    cpu->last_undef_pc = insn_phys;
                    cpu->last_undef_op = op2;
                    break;
            }
            break;
        }

        /* --- BCD Adjustments --- */
        case 0x27: { /* DAA */
            uint8_t al = get_r8(cpu, 0);
            bool old_cf = (cpu->flags & X86_FLAG_CF) != 0;
            bool af = false, cf = false;
            if (((al & 0x0FU) > 9U) || (cpu->flags & X86_FLAG_AF)) {
                uint16_t tmp = (uint16_t)al + 6U;
                al = (uint8_t)tmp;
                cf = old_cf || (tmp > 0xFFU);
                af = true;
            }
            if ((get_r8(cpu, 0) > 0x99U) || old_cf) {
                al = (uint8_t)(al + 0x60U);
                cf = true;
            }
            set_r8(cpu, 0, al);
            set_szp8(cpu, al);
            set_flag(cpu, X86_FLAG_AF, af);
            set_flag(cpu, X86_FLAG_CF, cf);
            cycles = 4;
            break;
        }
        case 0x2F: { /* DAS */
            uint8_t orig_al = get_r8(cpu, 0);
            uint8_t al = orig_al;
            bool old_cf = (cpu->flags & X86_FLAG_CF) != 0;
            bool af = false, cf = false;
            if (((al & 0x0FU) > 9U) || (cpu->flags & X86_FLAG_AF)) {
                uint16_t tmp = (uint16_t)al - 6U;
                al = (uint8_t)tmp;
                cf = old_cf || (tmp > 0xFFU);
                af = true;
            }
            if ((orig_al > 0x99U) || old_cf) {
                al = (uint8_t)(al - 0x60U);
                cf = true;
            }
            set_r8(cpu, 0, al);
            set_szp8(cpu, al);
            set_flag(cpu, X86_FLAG_AF, af);
            set_flag(cpu, X86_FLAG_CF, cf);
            cycles = 4;
            break;
        }
        case 0x37: { /* AAA */
            uint8_t al = get_r8(cpu, 0);
            uint8_t ah = get_r8(cpu, 4);
            if (((al & 0x0FU) > 9U) || (cpu->flags & X86_FLAG_AF)) {
                al = (uint8_t)((al + 6U) & 0x0FU);
                ah = (uint8_t)(ah + 1U);
                set_flag(cpu, X86_FLAG_AF | X86_FLAG_CF, true);
            } else {
                al &= 0x0FU;
                set_flag(cpu, X86_FLAG_AF | X86_FLAG_CF, false);
            }
            set_r8(cpu, 0, al);
            set_r8(cpu, 4, ah);
            cycles = 6;
            break;
        }
        case 0x3F: { /* AAS */
            uint8_t al = get_r8(cpu, 0);
            uint8_t ah = get_r8(cpu, 4);
            if (((al & 0x0FU) > 9U) || (cpu->flags & X86_FLAG_AF)) {
                al = (uint8_t)((al - 6U) & 0x0FU);
                ah = (uint8_t)(ah - 1U);
                set_flag(cpu, X86_FLAG_AF | X86_FLAG_CF, true);
            } else {
                al &= 0x0FU;
                set_flag(cpu, X86_FLAG_AF | X86_FLAG_CF, false);
            }
            set_r8(cpu, 0, al);
            set_r8(cpu, 4, ah);
            cycles = 6;
            break;
        }

        /* --- INC / DEC r16 --- */
        case 0x40: case 0x41: case 0x42: case 0x43:
        case 0x44: case 0x45: case 0x46: case 0x47:
            cpu->regs[op & 7] = inc16(cpu, cpu->regs[op & 7]);
            cycles = 2;
            break;
        case 0x48: case 0x49: case 0x4A: case 0x4B:
        case 0x4C: case 0x4D: case 0x4E: case 0x4F:
            cpu->regs[op & 7] = dec16(cpu, cpu->regs[op & 7]);
            cycles = 2;
            break;

        /* --- PUSH / POP r16 --- */
        case 0x50: case 0x51: case 0x52: case 0x53:
        case 0x55: case 0x56: case 0x57:
            push16(cpu, cpu->regs[op & 7]);
            cycles = 6;
            break;
        case 0x54: { /* PUSH SP */
            uint16_t sp = cpu->regs[X86_REG_SP];
            if (cpu->model == X86_MODEL_80186) {
                push16(cpu, (uint16_t)(sp - 2U));
            } else {
                push16(cpu, sp);
            }
            cycles = 6;
            break;
        }
        case 0x58: case 0x59: case 0x5A: case 0x5B:
        case 0x5C: case 0x5D: case 0x5E: case 0x5F:
            cpu->regs[op & 7] = pop16(cpu);
            cycles = 6;
            break;

        /* --- 80186 / 80286 Extensions (0x60..0x6F) --- */
        case 0x60: { /* PUSHA */
            uint16_t sp = cpu->regs[X86_REG_SP];
            push16(cpu, cpu->regs[X86_REG_AX]);
            push16(cpu, cpu->regs[X86_REG_CX]);
            push16(cpu, cpu->regs[X86_REG_DX]);
            push16(cpu, cpu->regs[X86_REG_BX]);
            push16(cpu, sp);
            push16(cpu, cpu->regs[X86_REG_BP]);
            push16(cpu, cpu->regs[X86_REG_SI]);
            push16(cpu, cpu->regs[X86_REG_DI]);
            cycles = 19;
            break;
        }
        case 0x61: { /* POPA */
            cpu->regs[X86_REG_DI] = pop16(cpu);
            cpu->regs[X86_REG_SI] = pop16(cpu);
            cpu->regs[X86_REG_BP] = pop16(cpu);
            (void)pop16(cpu); /* discard SP */
            cpu->regs[X86_REG_BX] = pop16(cpu);
            cpu->regs[X86_REG_DX] = pop16(cpu);
            cpu->regs[X86_REG_CX] = pop16(cpu);
            cpu->regs[X86_REG_AX] = pop16(cpu);
            cycles = 19;
            break;
        }
        case 0x62: { /* BOUND r16, m16&16 */
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            if (m.mod != 3) {
                int16_t idx = (int16_t)cpu->regs[m.reg];
                int16_t lo  = (int16_t)mem_r16(cpu, m.seg, m.off);
                int16_t hi  = (int16_t)mem_r16(cpu, m.seg, (uint16_t)(m.off + 2U));
                if (idx < lo || idx > hi) {
                    cpu->ip = start_ip;
                    x86_raise_int(cpu, 5U);
                }
            }
            cycles = 16;
            break;
        }
        case 0x68: /* PUSH imm16 */
            push16(cpu, fetch16(cpu));
            cycles = 6;
            break;
        case 0x69: { /* IMUL r16, r/m16, imm16 */
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            int16_t a = (int16_t)rm_r16(cpu, &m);
            int16_t b = (int16_t)fetch16(cpu);
            int32_t p = (int32_t)a * (int32_t)b;
            cpu->regs[m.reg] = (uint16_t)p;
            bool ov = (p != (int32_t)(int16_t)p);
            set_flag(cpu, X86_FLAG_CF | X86_FLAG_OF, ov);
            cycles = 22;
            break;
        }
        case 0x6A: /* PUSH sign-ext imm8 */
            push16(cpu, (uint16_t)(int16_t)(int8_t)fetch8(cpu));
            cycles = 6;
            break;
        case 0x6B: { /* IMUL r16, r/m16, imm8 */
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            int16_t a = (int16_t)rm_r16(cpu, &m);
            int16_t b = (int16_t)(int8_t)fetch8(cpu);
            int32_t p = (int32_t)a * (int32_t)b;
            cpu->regs[m.reg] = (uint16_t)p;
            bool ov = (p != (int32_t)(int16_t)p);
            set_flag(cpu, X86_FLAG_CF | X86_FLAG_OF, ov);
            cycles = 22;
            break;
        }
        case 0x6C: /* INSB */
        case 0x6D: /* INSW */ {
            bool is16 = (op == 0x6DU);
            int16_t step = (cpu->flags & X86_FLAG_DF) ? (is16 ? -2 : -1) : (is16 ? 2 : 1);
            uint16_t port = cpu->regs[X86_REG_DX];
            uint32_t count = rep ? cpu->regs[X86_REG_CX] : 1U;
            cycles = 8;
            while (count > 0) {
                if (is16) mem_w16(cpu, cpu->sregs[X86_SEG_ES], cpu->regs[X86_REG_DI], io_r16(cpu, port));
                else      mem_w8(cpu, cpu->sregs[X86_SEG_ES], cpu->regs[X86_REG_DI], io_r8(cpu, port));
                cpu->regs[X86_REG_DI] = (uint16_t)(cpu->regs[X86_REG_DI] + step);
                count--;
                if (rep) cpu->regs[X86_REG_CX]--;
                cycles += 5;
            }
            break;
        }
        case 0x6E: /* OUTSB */
        case 0x6F: /* OUTSW */ {
            bool is16 = (op == 0x6FU);
            int16_t step = (cpu->flags & X86_FLAG_DF) ? (is16 ? -2 : -1) : (is16 ? 2 : 1);
            uint16_t port = cpu->regs[X86_REG_DX];
            uint32_t count = rep ? cpu->regs[X86_REG_CX] : 1U;
            cycles = 8;
            while (count > 0) {
                if (is16) io_w16(cpu, port, mem_r16(cpu, src_seg, cpu->regs[X86_REG_SI]));
                else      io_w8(cpu, port, mem_r8(cpu, src_seg, cpu->regs[X86_REG_SI]));
                cpu->regs[X86_REG_SI] = (uint16_t)(cpu->regs[X86_REG_SI] + step);
                count--;
                if (rep) cpu->regs[X86_REG_CX]--;
                cycles += 5;
            }
            break;
        }

        /* --- Conditional Jumps Jcc rel8 --- */
        case 0x70: case 0x71: case 0x72: case 0x73:
        case 0x74: case 0x75: case 0x76: case 0x77:
        case 0x78: case 0x79: case 0x7A: case 0x7B:
        case 0x7C: case 0x7D: case 0x7E: case 0x7F: {
            int8_t rel = (int8_t)fetch8(cpu);
            if (eval_jcc(cpu, op)) {
                cpu->ip = (uint16_t)(cpu->ip + (uint16_t)(int16_t)rel);
                cycles = 13;
            } else {
                cycles = 3;
            }
            break;
        }

        /* --- Immediate ALU Group 1 --- */
        case 0x80:
        case 0x82: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            uint8_t imm = fetch8(cpu);
            bool wb;
            uint8_t r = alu_op8(cpu, m.reg, rm_r8(cpu, &m), imm, &wb);
            if (wb) rm_w8(cpu, &m, r);
            cycles = (m.mod == 3) ? 4 : 12;
            break;
        }
        case 0x81: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            uint16_t imm = fetch16(cpu);
            bool wb;
            uint16_t r = alu_op16(cpu, m.reg, rm_r16(cpu, &m), imm, &wb);
            if (wb) rm_w16(cpu, &m, r);
            cycles = (m.mod == 3) ? 4 : 12;
            break;
        }
        case 0x83: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            uint16_t imm = (uint16_t)(int16_t)(int8_t)fetch8(cpu);
            bool wb;
            uint16_t r = alu_op16(cpu, m.reg, rm_r16(cpu, &m), imm, &wb);
            if (wb) rm_w16(cpu, &m, r);
            cycles = (m.mod == 3) ? 4 : 12;
            break;
        }

        /* --- TEST & XCHG --- */
        case 0x84: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            (void)alu_logic8(cpu, (uint8_t)(rm_r8(cpu, &m) & get_r8(cpu, m.reg)));
            cycles = (m.mod == 3) ? 3 : 8;
            break;
        }
        case 0x85: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            (void)alu_logic16(cpu, (uint16_t)(rm_r16(cpu, &m) & cpu->regs[m.reg]));
            cycles = (m.mod == 3) ? 3 : 8;
            break;
        }
        case 0x86: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            uint8_t a = rm_r8(cpu, &m);
            uint8_t b = get_r8(cpu, m.reg);
            rm_w8(cpu, &m, b);
            set_r8(cpu, m.reg, a);
            cycles = (m.mod == 3) ? 4 : 12;
            break;
        }
        case 0x87: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            uint16_t a = rm_r16(cpu, &m);
            uint16_t b = cpu->regs[m.reg];
            rm_w16(cpu, &m, b);
            cpu->regs[m.reg] = a;
            cycles = (m.mod == 3) ? 4 : 12;
            break;
        }

        /* --- MOV / LEA / POP r/m --- */
        case 0x88: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            rm_w8(cpu, &m, get_r8(cpu, m.reg));
            cycles = (m.mod == 3) ? 2 : 8;
            break;
        }
        case 0x89: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            rm_w16(cpu, &m, cpu->regs[m.reg]);
            cycles = (m.mod == 3) ? 2 : 8;
            break;
        }
        case 0x8A: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            set_r8(cpu, m.reg, rm_r8(cpu, &m));
            cycles = (m.mod == 3) ? 2 : 8;
            break;
        }
        case 0x8B: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            cpu->regs[m.reg] = rm_r16(cpu, &m);
            cycles = (m.mod == 3) ? 2 : 8;
            break;
        }
        case 0x8C: { /* MOV r/m16, Sreg */
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            rm_w16(cpu, &m, cpu->sregs[m.reg & 3]);
            cycles = (m.mod == 3) ? 2 : 8;
            break;
        }
        case 0x8D: { /* LEA */
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            cpu->regs[m.reg] = m.off;
            cycles = 4;
            break;
        }
        case 0x8E: { /* MOV Sreg, r/m16 */
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            int s = m.reg & 3;
            cpu->sregs[s] = rm_r16(cpu, &m);
            if (s == X86_SEG_SS) cpu->inhibit_irq = true;
            cycles = (m.mod == 3) ? 2 : 8;
            break;
        }
        case 0x8F: { /* POP r/m16 */
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            rm_w16(cpu, &m, pop16(cpu));
            cycles = 10;
            break;
        }

        /* --- NOP / XCHG AX, r16 --- */
        case 0x90: cycles = 3; break;
        case 0x91: case 0x92: case 0x93:
        case 0x94: case 0x95: case 0x96: case 0x97: {
            uint16_t tmp = cpu->regs[X86_REG_AX];
            cpu->regs[X86_REG_AX] = cpu->regs[op & 7];
            cpu->regs[op & 7] = tmp;
            cycles = 3;
            break;
        }

        /* --- CBW / CWD / CALLF / WAIT / Flags --- */
        case 0x98: /* CBW */
            cpu->regs[X86_REG_AX] = (uint16_t)(int16_t)(int8_t)get_r8(cpu, 0);
            cycles = 2;
            break;
        case 0x99: /* CWD */
            cpu->regs[X86_REG_DX] = (cpu->regs[X86_REG_AX] & 0x8000U) ? 0xFFFFU : 0x0000U;
            cycles = 2;
            break;
        case 0x9A: { /* CALL ptr16:16 */
            uint16_t new_ip = fetch16(cpu);
            uint16_t new_cs = fetch16(cpu);
            push16(cpu, cpu->sregs[X86_SEG_CS]);
            push16(cpu, cpu->ip);
            cpu->ip = new_ip;
            cpu->sregs[X86_SEG_CS] = new_cs;
            cycles = 18;
            break;
        }
        case 0x9B: /* WAIT / FWAIT */
            cycles = 3;
            break;
        case 0x9C: /* PUSHF */
            push16(cpu, norm_flags(cpu, cpu->flags));
            cycles = 6;
            break;
        case 0x9D: /* POPF */
            cpu->flags = norm_flags(cpu, pop16(cpu));
            cycles = 6;
            break;
        case 0x9E: /* SAHF */
            cpu->flags = norm_flags(cpu, (uint16_t)((cpu->flags & 0xFF00U) | (uint16_t)get_r8(cpu, 4)));
            cycles = 3;
            break;
        case 0x9F: /* LAHF */
            set_r8(cpu, 4, (uint8_t)(norm_flags(cpu, cpu->flags) & 0xFFU));
            cycles = 3;
            break;

        /* --- MOV moffs --- */
        case 0xA0: {
            uint16_t off = fetch16(cpu);
            set_r8(cpu, 0, mem_r8(cpu, src_seg, off));
            cycles = 6;
            break;
        }
        case 0xA1: {
            uint16_t off = fetch16(cpu);
            cpu->regs[X86_REG_AX] = mem_r16(cpu, src_seg, off);
            cycles = 6;
            break;
        }
        case 0xA2: {
            uint16_t off = fetch16(cpu);
            mem_w8(cpu, src_seg, off, get_r8(cpu, 0));
            cycles = 6;
            break;
        }
        case 0xA3: {
            uint16_t off = fetch16(cpu);
            mem_w16(cpu, src_seg, off, cpu->regs[X86_REG_AX]);
            cycles = 6;
            break;
        }

        /* --- String Operations --- */
        case 0xA4: /* MOVSB */
        case 0xA5: /* MOVSW */ {
            bool is16 = (op == 0xA5U);
            int16_t step = (cpu->flags & X86_FLAG_DF) ? (is16 ? -2 : -1) : (is16 ? 2 : 1);
            uint32_t count = rep ? cpu->regs[X86_REG_CX] : 1U;
            cycles = 6;
            while (count > 0) {
                if (is16) mem_w16(cpu, cpu->sregs[X86_SEG_ES], cpu->regs[X86_REG_DI],
                                  mem_r16(cpu, src_seg, cpu->regs[X86_REG_SI]));
                else      mem_w8(cpu, cpu->sregs[X86_SEG_ES], cpu->regs[X86_REG_DI],
                                 mem_r8(cpu, src_seg, cpu->regs[X86_REG_SI]));
                cpu->regs[X86_REG_SI] = (uint16_t)(cpu->regs[X86_REG_SI] + step);
                cpu->regs[X86_REG_DI] = (uint16_t)(cpu->regs[X86_REG_DI] + step);
                count--;
                if (rep) cpu->regs[X86_REG_CX]--;
                cycles += 4;
            }
            break;
        }
        case 0xA6: /* CMPSB */
        case 0xA7: /* CMPSW */ {
            bool is16 = (op == 0xA7U);
            int16_t step = (cpu->flags & X86_FLAG_DF) ? (is16 ? -2 : -1) : (is16 ? 2 : 1);
            uint32_t count = rep ? cpu->regs[X86_REG_CX] : 1U;
            cycles = 6;
            while (count > 0) {
                if (is16) (void)alu_sub16(cpu, mem_r16(cpu, src_seg, cpu->regs[X86_REG_SI]),
                                          mem_r16(cpu, cpu->sregs[X86_SEG_ES], cpu->regs[X86_REG_DI]), 0);
                else      (void)alu_sub8(cpu, mem_r8(cpu, src_seg, cpu->regs[X86_REG_SI]),
                                         mem_r8(cpu, cpu->sregs[X86_SEG_ES], cpu->regs[X86_REG_DI]), 0);
                cpu->regs[X86_REG_SI] = (uint16_t)(cpu->regs[X86_REG_SI] + step);
                cpu->regs[X86_REG_DI] = (uint16_t)(cpu->regs[X86_REG_DI] + step);
                count--;
                if (rep) cpu->regs[X86_REG_CX]--;
                cycles += 6;
                if (rep == 2 && !(cpu->flags & X86_FLAG_ZF)) break;
                if (rep == 1 &&  (cpu->flags & X86_FLAG_ZF)) break;
            }
            break;
        }
        case 0xA8: /* TEST AL, imm8 */
            (void)alu_logic8(cpu, (uint8_t)(get_r8(cpu, 0) & fetch8(cpu)));
            cycles = 3;
            break;
        case 0xA9: /* TEST AX, imm16 */
            (void)alu_logic16(cpu, (uint16_t)(cpu->regs[X86_REG_AX] & fetch16(cpu)));
            cycles = 3;
            break;
        case 0xAA: /* STOSB */
        case 0xAB: /* STOSW */ {
            bool is16 = (op == 0xABU);
            int16_t step = (cpu->flags & X86_FLAG_DF) ? (is16 ? -2 : -1) : (is16 ? 2 : 1);
            uint32_t count = rep ? cpu->regs[X86_REG_CX] : 1U;
            uint16_t ax = cpu->regs[X86_REG_AX];
            uint8_t  al = (uint8_t)(ax & 0xFFU);
            cycles = 5;
            while (count > 0) {
                if (is16) mem_w16(cpu, cpu->sregs[X86_SEG_ES], cpu->regs[X86_REG_DI], ax);
                else      mem_w8(cpu, cpu->sregs[X86_SEG_ES], cpu->regs[X86_REG_DI], al);
                cpu->regs[X86_REG_DI] = (uint16_t)(cpu->regs[X86_REG_DI] + step);
                count--;
                if (rep) cpu->regs[X86_REG_CX]--;
                cycles += 3;
            }
            break;
        }
        case 0xAC: /* LODSB */
        case 0xAD: /* LODSW */ {
            bool is16 = (op == 0xADU);
            int16_t step = (cpu->flags & X86_FLAG_DF) ? (is16 ? -2 : -1) : (is16 ? 2 : 1);
            uint32_t count = rep ? cpu->regs[X86_REG_CX] : 1U;
            cycles = 5;
            while (count > 0) {
                if (is16) cpu->regs[X86_REG_AX] = mem_r16(cpu, src_seg, cpu->regs[X86_REG_SI]);
                else      set_r8(cpu, 0, mem_r8(cpu, src_seg, cpu->regs[X86_REG_SI]));
                cpu->regs[X86_REG_SI] = (uint16_t)(cpu->regs[X86_REG_SI] + step);
                count--;
                if (rep) cpu->regs[X86_REG_CX]--;
                cycles += 3;
            }
            break;
        }
        case 0xAE: /* SCASB */
        case 0xAF: /* SCASW */ {
            bool is16 = (op == 0xAFU);
            int16_t step = (cpu->flags & X86_FLAG_DF) ? (is16 ? -2 : -1) : (is16 ? 2 : 1);
            uint32_t count = rep ? cpu->regs[X86_REG_CX] : 1U;
            cycles = 5;
            while (count > 0) {
                if (is16) (void)alu_sub16(cpu, cpu->regs[X86_REG_AX],
                                          mem_r16(cpu, cpu->sregs[X86_SEG_ES], cpu->regs[X86_REG_DI]), 0);
                else      (void)alu_sub8(cpu, get_r8(cpu, 0),
                                         mem_r8(cpu, cpu->sregs[X86_SEG_ES], cpu->regs[X86_REG_DI]), 0);
                cpu->regs[X86_REG_DI] = (uint16_t)(cpu->regs[X86_REG_DI] + step);
                count--;
                if (rep) cpu->regs[X86_REG_CX]--;
                cycles += 5;
                if (rep == 2 && !(cpu->flags & X86_FLAG_ZF)) break;
                if (rep == 1 &&  (cpu->flags & X86_FLAG_ZF)) break;
            }
            break;
        }

        /* --- MOV reg, imm --- */
        case 0xB0: case 0xB1: case 0xB2: case 0xB3:
        case 0xB4: case 0xB5: case 0xB6: case 0xB7:
            set_r8(cpu, op & 7, fetch8(cpu));
            cycles = 2;
            break;
        case 0xB8: case 0xB9: case 0xBA: case 0xBB:
        case 0xBC: case 0xBD: case 0xBE: case 0xBF:
            cpu->regs[op & 7] = fetch16(cpu);
            cycles = 2;
            break;

        /* --- 80186 Shift/Rotate r/m, imm8 --- */
        case 0xC0: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            uint8_t cnt = fetch8(cpu);
            rm_w8(cpu, &m, shift8(cpu, m.reg, rm_r8(cpu, &m), cnt));
            cycles = 6 + (cnt & 0x1F);
            break;
        }
        case 0xC1: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            uint8_t cnt = fetch8(cpu);
            rm_w16(cpu, &m, shift16(cpu, m.reg, rm_r16(cpu, &m), cnt));
            cycles = 6 + (cnt & 0x1F);
            break;
        }

        /* --- RET / LES / LDS / MOV r/m, imm / ENTER / LEAVE / RETF / INT / IRET --- */
        case 0xC2: { /* RET imm16 */
            uint16_t imm = fetch16(cpu);
            cpu->ip = pop16(cpu);
            cpu->regs[X86_REG_SP] = (uint16_t)(cpu->regs[X86_REG_SP] + imm);
            cycles = 12;
            break;
        }
        case 0xC3: /* RET */
            cpu->ip = pop16(cpu);
            cycles = 10;
            break;
        case 0xC4: { /* LES */
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            cpu->regs[m.reg] = mem_r16(cpu, m.seg, m.off);
            cpu->sregs[X86_SEG_ES] = mem_r16(cpu, m.seg, (uint16_t)(m.off + 2U));
            cycles = (cpu->model == X86_MODEL_80186) ? 22 : 18;
            break;
        }
        case 0xC5: { /* LDS */
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            cpu->regs[m.reg] = mem_r16(cpu, m.seg, m.off);
            cpu->sregs[X86_SEG_DS] = mem_r16(cpu, m.seg, (uint16_t)(m.off + 2U));
            cycles = (cpu->model == X86_MODEL_80186) ? 22 : 18;
            break;
        }
        case 0xC6: { /* MOV r/m8, imm8 */
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            rm_w8(cpu, &m, fetch8(cpu));
            cycles = (m.mod == 3) ? 3 : 8;
            break;
        }
        case 0xC7: { /* MOV r/m16, imm16 */
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            rm_w16(cpu, &m, fetch16(cpu));
            cycles = (m.mod == 3) ? 3 : 8;
            break;
        }
        case 0xC8: { /* ENTER imm16, imm8 */
            uint16_t size  = fetch16(cpu);
            uint8_t  level = (uint8_t)(fetch8(cpu) & 0x1FU);
            push16(cpu, cpu->regs[X86_REG_BP]);
            uint16_t frame_temp = cpu->regs[X86_REG_SP];
            if (level > 0) {
                for (uint8_t i = 1; i < level; i++) {
                    cpu->regs[X86_REG_BP] = (uint16_t)(cpu->regs[X86_REG_BP] - 2U);
                    push16(cpu, mem_r16(cpu, cpu->sregs[X86_SEG_SS], cpu->regs[X86_REG_BP]));
                }
                push16(cpu, frame_temp);
            }
            cpu->regs[X86_REG_BP] = frame_temp;
            cpu->regs[X86_REG_SP] = (uint16_t)(cpu->regs[X86_REG_SP] - size);
            cycles = 15 + 4 * level;
            break;
        }
        case 0xC9: /* LEAVE */
            cpu->regs[X86_REG_SP] = cpu->regs[X86_REG_BP];
            cpu->regs[X86_REG_BP] = pop16(cpu);
            cycles = 8;
            break;
        case 0xCA: { /* RETF imm16 */
            uint16_t imm = fetch16(cpu);
            cpu->ip = pop16(cpu);
            cpu->sregs[X86_SEG_CS] = pop16(cpu);
            cpu->regs[X86_REG_SP] = (uint16_t)(cpu->regs[X86_REG_SP] + imm);
            cycles = 16;
            break;
        }
        case 0xCB: /* RETF */
            cpu->ip = pop16(cpu);
            cpu->sregs[X86_SEG_CS] = pop16(cpu);
            cycles = 14;
            break;
        case 0xCC: /* INT 3 */
            x86_raise_int(cpu, 3U);
            cycles = 28;
            break;
        case 0xCD: { /* INT imm8 */
            uint8_t vec = fetch8(cpu);
            x86_raise_int(cpu, vec);
            cycles = 28;
            break;
        }
        case 0xCE: /* INTO */
            if (cpu->flags & X86_FLAG_OF) {
                x86_raise_int(cpu, 4U);
                cycles = 28;
            } else {
                cycles = 4;
            }
            break;
        case 0xCF: /* IRET */
            cpu->ip = pop16(cpu);
            cpu->sregs[X86_SEG_CS] = pop16(cpu);
            cpu->flags = norm_flags(cpu, pop16(cpu));
            cycles = 20;
            break;

        /* --- Shift / Rotate by 1 or CL --- */
        case 0xD0: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            rm_w8(cpu, &m, shift8(cpu, m.reg, rm_r8(cpu, &m), 1));
            cycles = (m.mod == 3) ? 2 : 8;
            break;
        }
        case 0xD1: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            rm_w16(cpu, &m, shift16(cpu, m.reg, rm_r16(cpu, &m), 1));
            cycles = (m.mod == 3) ? 2 : 8;
            break;
        }
        case 0xD2: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            uint8_t cnt = get_r8(cpu, 1); /* CL */
            rm_w8(cpu, &m, shift8(cpu, m.reg, rm_r8(cpu, &m), cnt));
            cycles = 6 + (cnt & 0x1F);
            break;
        }
        case 0xD3: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            uint8_t cnt = get_r8(cpu, 1); /* CL */
            rm_w16(cpu, &m, shift16(cpu, m.reg, rm_r16(cpu, &m), cnt));
            cycles = 6 + (cnt & 0x1F);
            break;
        }

        /* --- AAM / AAD / SALC / XLAT --- */
        case 0xD4: { /* AAM */
            uint8_t base = fetch8(cpu);
            if (base == 0) {
                cpu->ip = start_ip;
                x86_raise_int(cpu, 0U);
            } else {
                uint8_t al = get_r8(cpu, 0);
                set_r8(cpu, 4, (uint8_t)(al / base));
                set_r8(cpu, 0, (uint8_t)(al % base));
                set_szp8(cpu, get_r8(cpu, 0));
            }
            cycles = 16;
            break;
        }
        case 0xD5: { /* AAD */
            uint8_t base = fetch8(cpu);
            uint8_t al = (uint8_t)(get_r8(cpu, 0) + get_r8(cpu, 4) * base);
            set_r8(cpu, 0, al);
            set_r8(cpu, 4, 0);
            set_szp8(cpu, al);
            cycles = 14;
            break;
        }
        case 0xD6: /* SALC */
            set_r8(cpu, 0, (cpu->flags & X86_FLAG_CF) ? 0xFFU : 0x00U);
            cycles = 3;
            break;
        case 0xD7: /* XLAT */
            set_r8(cpu, 0, mem_r8(cpu, src_seg, (uint16_t)(cpu->regs[X86_REG_BX] + get_r8(cpu, 0))));
            cycles = 6;
            break;

        /* --- 80287 FPU Escape Opcodes (0xD8..0xDF) --- */
        case 0xD8: case 0xD9: case 0xDA: case 0xDB:
        case 0xDC: case 0xDD: case 0xDE: case 0xDF:
            cycles = exec_fpu(cpu, op, seg_ovr, insn_phys);
            break;

        /* --- LOOP / JCXZ --- */
        case 0xE0: { /* LOOPNE */
            int8_t rel = (int8_t)fetch8(cpu);
            cpu->regs[X86_REG_CX]--;
            if (cpu->regs[X86_REG_CX] != 0 && !(cpu->flags & X86_FLAG_ZF)) {
                cpu->ip = (uint16_t)(cpu->ip + (uint16_t)(int16_t)rel);
                cycles = 10;
            } else {
                cycles = 5;
            }
            break;
        }
        case 0xE1: { /* LOOPE */
            int8_t rel = (int8_t)fetch8(cpu);
            cpu->regs[X86_REG_CX]--;
            if (cpu->regs[X86_REG_CX] != 0 && (cpu->flags & X86_FLAG_ZF)) {
                cpu->ip = (uint16_t)(cpu->ip + (uint16_t)(int16_t)rel);
                cycles = 10;
            } else {
                cycles = 5;
            }
            break;
        }
        case 0xE2: { /* LOOP */
            int8_t rel = (int8_t)fetch8(cpu);
            cpu->regs[X86_REG_CX]--;
            if (cpu->regs[X86_REG_CX] != 0) {
                cpu->ip = (uint16_t)(cpu->ip + (uint16_t)(int16_t)rel);
                cycles = (cpu->ip & 1U) ? 16 : 15;
            } else {
                cycles = 5;
            }
            break;
        }
        case 0xE3: { /* JCXZ */
            int8_t rel = (int8_t)fetch8(cpu);
            if (cpu->regs[X86_REG_CX] == 0) {
                cpu->ip = (uint16_t)(cpu->ip + (uint16_t)(int16_t)rel);
                cycles = 8;
            } else {
                cycles = 4;
            }
            break;
        }

        /* --- Port I/O & Direct Calls/Jumps --- */
        case 0xE4: set_r8(cpu, 0, io_r8(cpu, fetch8(cpu))); cycles = 8; break;
        case 0xE5: cpu->regs[X86_REG_AX] = io_r16(cpu, fetch8(cpu)); cycles = 8; break;
        case 0xE6: io_w8(cpu, fetch8(cpu), get_r8(cpu, 0)); cycles = 8; break;
        case 0xE7: io_w16(cpu, fetch8(cpu), cpu->regs[X86_REG_AX]); cycles = 8; break;
        case 0xE8: { /* CALL rel16 */
            int16_t rel = (int16_t)fetch16(cpu);
            push16(cpu, cpu->ip);
            cpu->ip = (uint16_t)(cpu->ip + (uint16_t)rel);
            cycles = 12;
            break;
        }
        case 0xE9: { /* JMP rel16 */
            int16_t rel = (int16_t)fetch16(cpu);
            cpu->ip = (uint16_t)(cpu->ip + (uint16_t)rel);
            cycles = 8;
            break;
        }
        case 0xEA: { /* JMP ptr16:16 */
            uint16_t new_ip = fetch16(cpu);
            uint16_t new_cs = fetch16(cpu);
            cpu->ip = new_ip;
            cpu->sregs[X86_SEG_CS] = new_cs;
            cycles = 12;
            break;
        }
        case 0xEB: { /* JMP rel8 */
            int8_t rel = (int8_t)fetch8(cpu);
            cpu->ip = (uint16_t)(cpu->ip + (uint16_t)(int16_t)rel);
            cycles = 7;
            break;
        }
        case 0xEC: set_r8(cpu, 0, io_r8(cpu, cpu->regs[X86_REG_DX])); cycles = 8; break;
        case 0xED: cpu->regs[X86_REG_AX] = io_r16(cpu, cpu->regs[X86_REG_DX]); cycles = 8; break;
        case 0xEE: io_w8(cpu, cpu->regs[X86_REG_DX], get_r8(cpu, 0)); cycles = 8; break;
        case 0xEF: io_w16(cpu, cpu->regs[X86_REG_DX], cpu->regs[X86_REG_AX]); cycles = 8; break;

        /* --- Miscellaneous Control & Flags --- */
        case 0xF1: /* INT1 / ICEBP */
            x86_raise_int(cpu, 1U);
            cycles = 28;
            break;
        case 0xF4: /* HLT */
            cpu->halted = true;
            cycles = 4;
            break;
        case 0xF5: /* CMC */
            cpu->flags ^= X86_FLAG_CF;
            cycles = 2;
            break;
        case 0xF8: cpu->flags &= (uint16_t)~X86_FLAG_CF; cycles = 2; break;
        case 0xF9: cpu->flags |= X86_FLAG_CF;            cycles = 2; break;
        case 0xFA: cpu->flags &= (uint16_t)~X86_FLAG_IF; cycles = 2; break;
        case 0xFB: cpu->flags |= X86_FLAG_IF; cpu->inhibit_irq = true; cycles = 2; break;
        case 0xFC: cpu->flags &= (uint16_t)~X86_FLAG_DF; cycles = 2; break;
        case 0xFD: cpu->flags |= X86_FLAG_DF;            cycles = 2; break;

        /* --- Unary Group 3 (8-bit) --- */
        case 0xF6: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            uint8_t v = rm_r8(cpu, &m);
            switch (m.reg) {
                case 0:
                case 1: /* TEST r/m8, imm8 */
                    (void)alu_logic8(cpu, (uint8_t)(v & fetch8(cpu)));
                    cycles = 6;
                    break;
                case 2: /* NOT */
                    rm_w8(cpu, &m, (uint8_t)~v);
                    cycles = 4;
                    break;
                case 3: /* NEG */
                    rm_w8(cpu, &m, alu_sub8(cpu, 0, v, 0));
                    cycles = 4;
                    break;
                case 4: { /* MUL r/m8 */
                    uint16_t p = (uint16_t)get_r8(cpu, 0) * (uint16_t)v;
                    cpu->regs[X86_REG_AX] = p;
                    set_flag(cpu, X86_FLAG_CF | X86_FLAG_OF, (p & 0xFF00U) != 0);
                    cycles = 20;
                    break;
                }
                case 5: { /* IMUL r/m8 */
                    int16_t p = (int16_t)(int8_t)get_r8(cpu, 0) * (int16_t)(int8_t)v;
                    cpu->regs[X86_REG_AX] = (uint16_t)p;
                    set_flag(cpu, X86_FLAG_CF | X86_FLAG_OF, p != (int16_t)(int8_t)p);
                    cycles = 22;
                    break;
                }
                case 6: { /* DIV r/m8 */
                    if (v == 0) {
                        if (cpu->model != X86_MODEL_80186) cpu->ip = start_ip;
                        x86_raise_int(cpu, 0U);
                    } else {
                        uint16_t num = cpu->regs[X86_REG_AX];
                        uint16_t q = num / v;
                        uint16_t r = num % v;
                        if (q > 0xFFU) {
                            if (cpu->model != X86_MODEL_80186) cpu->ip = start_ip;
                            x86_raise_int(cpu, 0U);
                        } else {
                            set_r8(cpu, 0, (uint8_t)q);
                            set_r8(cpu, 4, (uint8_t)r);
                        }
                    }
                    cycles = 28;
                    break;
                }
                case 7: { /* IDIV r/m8 */
                    int8_t d = (int8_t)v;
                    if (d == 0) {
                        if (cpu->model != X86_MODEL_80186) cpu->ip = start_ip;
                        x86_raise_int(cpu, 0U);
                    } else {
                        int16_t num = (int16_t)cpu->regs[X86_REG_AX];
                        if (num == -32768 && d == -1) {
                            if (cpu->model != X86_MODEL_80186) cpu->ip = start_ip;
                            x86_raise_int(cpu, 0U);
                        } else {
                            int32_t q = (int32_t)num / (int32_t)d;
                            int32_t r = (int32_t)num % (int32_t)d;
                            if (q < -128 || q > 127) {
                                if (cpu->model != X86_MODEL_80186) cpu->ip = start_ip;
                                x86_raise_int(cpu, 0U);
                            } else {
                                set_r8(cpu, 0, (uint8_t)(int8_t)q);
                                set_r8(cpu, 4, (uint8_t)(int8_t)r);
                            }
                        }
                    }
                    cycles = 32;
                    break;
                }
            }
            break;
        }

        /* --- Unary Group 3 (16-bit) --- */
        case 0xF7: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            uint16_t v = rm_r16(cpu, &m);
            switch (m.reg) {
                case 0:
                case 1: /* TEST r/m16, imm16 */
                    (void)alu_logic16(cpu, (uint16_t)(v & fetch16(cpu)));
                    cycles = 6;
                    break;
                case 2: /* NOT */
                    rm_w16(cpu, &m, (uint16_t)~v);
                    cycles = 4;
                    break;
                case 3: /* NEG */
                    rm_w16(cpu, &m, alu_sub16(cpu, 0, v, 0));
                    cycles = 4;
                    break;
                case 4: { /* MUL r/m16 */
                    uint32_t p = (uint32_t)cpu->regs[X86_REG_AX] * (uint32_t)v;
                    cpu->regs[X86_REG_AX] = (uint16_t)(p & 0xFFFFU);
                    cpu->regs[X86_REG_DX] = (uint16_t)(p >> 16);
                    set_flag(cpu, X86_FLAG_CF | X86_FLAG_OF, cpu->regs[X86_REG_DX] != 0);
                    cycles = 28;
                    break;
                }
                case 5: { /* IMUL r/m16 */
                    int32_t p = (int32_t)(int16_t)cpu->regs[X86_REG_AX] * (int32_t)(int16_t)v;
                    cpu->regs[X86_REG_AX] = (uint16_t)(p & 0xFFFFU);
                    cpu->regs[X86_REG_DX] = (uint16_t)((uint32_t)p >> 16);
                    set_flag(cpu, X86_FLAG_CF | X86_FLAG_OF, p != (int32_t)(int16_t)p);
                    cycles = 30;
                    break;
                }
                case 6: { /* DIV r/m16 */
                    if (v == 0) {
                        if (cpu->model != X86_MODEL_80186) cpu->ip = start_ip;
                        x86_raise_int(cpu, 0U);
                    } else {
                        uint32_t num = ((uint32_t)cpu->regs[X86_REG_DX] << 16) | cpu->regs[X86_REG_AX];
                        uint32_t q = num / v;
                        uint32_t r = num % v;
                        if (q > 0xFFFFU) {
                            if (cpu->model != X86_MODEL_80186) cpu->ip = start_ip;
                            x86_raise_int(cpu, 0U);
                        } else {
                            cpu->regs[X86_REG_AX] = (uint16_t)q;
                            cpu->regs[X86_REG_DX] = (uint16_t)r;
                        }
                    }
                    cycles = 36;
                    break;
                }
                case 7: { /* IDIV r/m16 */
                    int16_t d = (int16_t)v;
                    if (d == 0) {
                        if (cpu->model != X86_MODEL_80186) cpu->ip = start_ip;
                        x86_raise_int(cpu, 0U);
                    } else {
                        int32_t num = (int32_t)(((uint32_t)cpu->regs[X86_REG_DX] << 16) | cpu->regs[X86_REG_AX]);
                        if (num == (int32_t)0x80000000U && d == -1) {
                            if (cpu->model != X86_MODEL_80186) cpu->ip = start_ip;
                            x86_raise_int(cpu, 0U);
                        } else {
                            int64_t q = (int64_t)num / (int64_t)d;
                            int64_t r = (int64_t)num % (int64_t)d;
                            if (q < -32768 || q > 32767) {
                                if (cpu->model != X86_MODEL_80186) cpu->ip = start_ip;
                                x86_raise_int(cpu, 0U);
                            } else {
                                cpu->regs[X86_REG_AX] = (uint16_t)(int16_t)q;
                                cpu->regs[X86_REG_DX] = (uint16_t)(int16_t)r;
                            }
                        }
                    }
                    cycles = 40;
                    break;
                }
            }
            break;
        }

        /* --- Group 4 (INC/DEC r/m8) --- */
        case 0xFE: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            if (m.reg == 0)      rm_w8(cpu, &m, inc8(cpu, rm_r8(cpu, &m)));
            else if (m.reg == 1) rm_w8(cpu, &m, dec8(cpu, rm_r8(cpu, &m)));
            cycles = (m.mod == 3) ? 3 : 10;
            break;
        }

        /* --- Group 5 (INC/DEC/CALL/JMP/PUSH r/m16) --- */
        case 0xFF: {
            modrm_t m; decode_modrm(cpu, seg_ovr, &m);
            switch (m.reg) {
                case 0: rm_w16(cpu, &m, inc16(cpu, rm_r16(cpu, &m))); cycles = (m.mod == 3) ? 3 : ((cpu->model == X86_MODEL_80186) ? 20 : 10); break;
                case 1: rm_w16(cpu, &m, dec16(cpu, rm_r16(cpu, &m))); cycles = (m.mod == 3) ? 3 : ((cpu->model == X86_MODEL_80186) ? 20 : 10); break;
                case 2: { /* CALL r/m16 */
                    uint16_t target = rm_r16(cpu, &m);
                    push16(cpu, cpu->ip);
                    cpu->ip = target;
                    cycles = 12;
                    break;
                }
                case 3: { /* CALL m16:16 */
                    uint16_t new_ip = mem_r16(cpu, m.seg, m.off);
                    uint16_t new_cs = mem_r16(cpu, m.seg, (uint16_t)(m.off + 2U));
                    push16(cpu, cpu->sregs[X86_SEG_CS]);
                    push16(cpu, cpu->ip);
                    cpu->ip = new_ip;
                    cpu->sregs[X86_SEG_CS] = new_cs;
                    cycles = 18;
                    break;
                }
                case 4: /* JMP r/m16 */
                    cpu->ip = rm_r16(cpu, &m);
                    cycles = 8;
                    break;
                case 5: { /* JMP m16:16 */
                    uint16_t new_ip = mem_r16(cpu, m.seg, m.off);
                    uint16_t new_cs = mem_r16(cpu, m.seg, (uint16_t)(m.off + 2U));
                    cpu->ip = new_ip;
                    cpu->sregs[X86_SEG_CS] = new_cs;
                    cycles = 14;
                    break;
                }
                case 6: /* PUSH r/m16 */
                    if (m.mod == 3 && m.rm == X86_REG_SP && cpu->model == X86_MODEL_80186) {
                        push16(cpu, (uint16_t)(cpu->regs[X86_REG_SP] - 2U));
                    } else {
                        push16(cpu, rm_r16(cpu, &m));
                    }
                    cycles = 8;
                    break;
                default:
                    cpu->undef_op_count++;
                    cpu->last_undef_pc = insn_phys;
                    cpu->last_undef_op = op;
                    break;
            }
            break;
        }

        default:
            cpu->undef_op_count++;
            cpu->last_undef_pc = insn_phys;
            cpu->last_undef_op = op;
            if (cpu->model == X86_MODEL_80186) {
                x86_raise_int(cpu, 6U);
            }
            cycles = 4;
            break;
    }

    cpu->insn_count++;
    cpu->cycles += (uint64_t)cycles;

    if (trap_before && !cpu->inhibit_irq) {
        x86_raise_int(cpu, 1U);
    }

    return cycles;
}
