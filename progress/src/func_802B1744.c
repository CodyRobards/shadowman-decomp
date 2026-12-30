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
void *spawn_effect(s32, s32, s32, f32, f32, s32); /* extern */
M2C_UNK play_contact_sound(void *);                      /* extern */
extern M2C_UNK gParticleVelBase;
extern f32 gSweepState[0xA3];
extern u8 gEffectBounced;

void func_802B1744(void *arg0, s32 arg1) {
    f32 sp18[3];
    f32 temp_fs0;
    f32 temp_fs0_2;

    if (arg1 == 0) {
        temp_fs0 = *(f32 *)0x216968;
        sp18[0] = gSweepState[0x20] + randomOffset(temp_fs0);
        sp18[1] = M2C_FIELD(&gSweepState, f32 *, 0x84) + randomOffset(temp_fs0);
        sp18[2] = M2C_FIELD(&gSweepState, f32 *, 0x88) + randomOffset(temp_fs0);
        temp_fs0_2 = randomScaled(*(f32 *)0x21696C) + *(f32 *)0x216970;
        spawn_effect(0x34, sp18, &gParticleVelBase, temp_fs0_2, randomScaled(*(f32 *)0x216974) + *(f32 *)0x216978, 3);
        if (!(M2C_FIELD(arg0, const u8 *, 0x50) & 4)) {
            play_contact_sound(arg0);
            M2C_FIELD(arg0, u8 *, 0x50) = (u8) (M2C_FIELD(arg0, const u8 *, 0x50) | 4);
        }
    }
    if (gEffectBounced == 0) {
        M2C_FIELD(arg0, s32 *, 0x30) = 0;
    }
}

