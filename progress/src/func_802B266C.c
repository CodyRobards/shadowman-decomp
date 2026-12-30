/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

f32 randomOffset(f32);                             /* extern */
f32 randomScaled(f32);                             /* extern */
M2C_UNK spawn_effect(M2C_UNK, f32 *, M2C_UNK *, f32, f32, s32); /* extern */
M2C_UNK play_effect_sound(void *, M2C_UNK);             /* extern */
extern M2C_UNK gParticleVelBase;
extern M2C_UNK gSweepState;
extern u8 gEffectBounced;

void func_802B266C(void *arg0, s32 arg1) {
    M2C_UNK *__base_D_8006A510;
    f32 sp18[3];
    f32 temp_fs0;
    f32 temp_fs0_2;

    if (arg1 == 0) {
        temp_fs0 = *(f32 *)0x2169D4;
        sp18[0] = M2C_FIELD((__base_D_8006A510 = &gSweepState), f32 *, 0x80) + randomOffset(temp_fs0);
        sp18[1] = M2C_FIELD(__base_D_8006A510, f32 *, 0x84) + randomOffset(temp_fs0);
        sp18[2] = M2C_FIELD(__base_D_8006A510, f32 *, 0x88) + randomOffset(temp_fs0);
        temp_fs0_2 = randomScaled(*(f32 *)0x2169D8) + *(f32 *)0x2169DC;
        spawn_effect(0x3D, sp18, &gParticleVelBase, temp_fs0_2, randomScaled(*(f32 *)0x2169E0) + *(f32 *)0x2169E4, 1);
        do { play_effect_sound(arg0, 2); } while (0);
    }
    if (gEffectBounced == 0) {
        M2C_FIELD(arg0, s32 *, 0x30) = 0;
    }
}

