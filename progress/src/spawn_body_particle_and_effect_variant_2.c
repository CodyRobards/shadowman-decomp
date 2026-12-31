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

M2C_UNK spawn_body_particle_and_effect(f32, f32);                    /* extern */

/**
 * Table-dispatched wrapper (no direct callers) spawning a body particle and effect via
 * spawn_body_particle_and_effect with the fixed offset constants at pool addresses 0x214F68/0x214F6C;
 * sibling variant_1 at 0x80286658 uses the preceding pair.
 */
void spawn_body_particle_and_effect_variant_2(void) {
    spawn_body_particle_and_effect(*(f32 *)0x214F68, *(f32 *)0x214F6C);
}

