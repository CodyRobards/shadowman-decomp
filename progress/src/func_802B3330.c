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

s32 play_sound_by_index();
s32 run_contact_callback();
s32 spawn_impact_particle_burst();
extern u8 gEffectBounced;

void func_802B3330(void *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 2) {
        run_contact_callback(arg0, arg2);
    }
    spawn_impact_particle_burst(arg0);
    if (gEffectBounced == 0) {
        M2C_FIELD(arg0, s32 *, 0x30) = 0;
    }
    if (!(M2C_FIELD(arg0, u8 *, 0x50) & 4)) {
        play_sound_by_index(arg0, 0x2A);
        M2C_FIELD(arg0, u8 *, 0x50) |= 4;
    }
}

