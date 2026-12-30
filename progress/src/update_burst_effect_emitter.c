/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 randomNext();                                /* extern */
f32 randomOffset(f32);                             /* extern */
f32 randomScaled(f32);                        /* extern */
M2C_UNK spawn_effect(M2C_UNK, f32 *, f32 *, f32, f32, s32); /* extern */
M2C_UNK spawn_scatter_particle(f32 *, f32 *, f32, f32, s32); /* extern */
M2C_UNK finish_expired_effect(void *);                      /* extern */
M2C_UNK update_effect();                            /* extern */
extern M2C_UNK gEffectFrameTimes;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x38, 0x3c, 0x40, 0x50, 0x54, 0x60, 0x64], gap at: 0x44. */
void update_burst_effect_emitter(void *arg0) {
    f32 sp18[3];
    f32 sp28[3];
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_fs1;
    f32 temp_fs1f;
    f32 temp_fv0;
    s32 temp_a0;
    s32 temp_ret;
    u32 var_s1;

    update_effect();
    temp_fv0 = M2C_FIELD(arg0, f32 *, 0x30) - M2C_FIELD(&gEffectFrameTimes, f32 *, 4);
    do { do { do { M2C_FIELD(arg0, f32 *, 0x30) = temp_fv0; } while (0); } while (0); } while (0);
    if (temp_fv0 <= 0.0f) {
        do { do { do { M2C_FIELD(arg0, f32 *, 0x30) = 0.0f; } while (0); } while (0); } while (0);
    }
    temp_fs0f = *(f32 *)0x21683C;
    temp_fs1f = *(f32 *)0x216840;
    temp_fs1 = *(f32 *)0x216844;
    var_s1 = 0;
    sp18[2] = 0.0f;
    sp18[0] = 0.0f;
    loop_goto_1:
    {
        do {
            sp28[0] = M2C_FIELD(arg0, f32 *, 0x54) + randomOffset(temp_fs0f);
            sp28[1] = M2C_FIELD(arg0, f32 *, 0x58) + randomOffset(temp_fs0f);
            sp28[2] = M2C_FIELD(arg0, f32 *, 0x5C) + randomOffset(temp_fs0f);
        } while (0);
        temp_ret = randomNext();
        temp_a0 = temp_ret / 10;
        if ((temp_ret % 10) >= 4) {
            do {
                sp18[1] = randomScaled(temp_fs1f) + temp_fs1f;
                spawn_scatter_particle(sp28, sp18, 0.9f, 10.0f, 2);
            } while (0);
            var_s1 += 1;
        } else {
            var_s1 += 1;
            do {
                sp18[1] = randomScaled(*(f32 *)0x216848);
                temp_fs0 = randomScaled(*(f32 *)0x21684C) + temp_fs1;
                spawn_effect(0x2C, sp28, sp18, temp_fs0, randomScaled(*(f32 *)0x216850) + temp_fs1, 1);
            } while (0);
        }
    }
    if (var_s1 < 8U)
    {
        goto loop_goto_1;
    }
    if (M2C_FIELD(arg0, f32 *, 0x30) <= 0.0f) {
        do { do { do { finish_expired_effect(arg0); } while (0); } while (0); } while (0);
    }
}

