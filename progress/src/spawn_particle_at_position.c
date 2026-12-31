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

void *spawn_particle();
extern char gWaterParticleTemplate[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x10, 0x20, 0x24, 0x28, 0x2c], gap at: 0x14. */
typedef struct { unsigned char pad_0[12]; float field_C; float field_10; float field_14; unsigned char pad_18[52]; float field_4C; float field_50; float field_54; } __repair_record_temp_v0;
/**
 * Spawns a particle at the given position (no velocity) using template data gWaterParticleTemplate, then fills in
 * its size (+0xC) and the following float fields (+0x10/+0x14) from the arguments. It also sets scale
 * (+0x4C) from the ROM constant at 0x21595C and both duration (+0x50) and life (+0x54) from the ROM
 * constant at 0x215960. If the particle pool is empty, it does nothing. Called by the underwater
 * camera/motion particle spawners.
 */
void spawn_particle_at_position(s32 position, f32 size, f32 field10Value, f32 field14Value) {
    f32 lifetime;
    void *particle;

    particle = spawn_particle(position, 0, gWaterParticleTemplate);
    if (particle != NULL) {
        ((__repair_record_temp_v0*)particle)->field_C = size;
        ((__repair_record_temp_v0*)particle)->field_10 = field10Value;
        ((__repair_record_temp_v0*)particle)->field_14 = field14Value;
        ((__repair_record_temp_v0*)particle)->field_4C = (f32) *(f32 *)0x21595C;
        lifetime = *(f32 *)0x215960;
        ((__repair_record_temp_v0*)particle)->field_54 = lifetime;
        ((__repair_record_temp_v0*)particle)->field_50 = lifetime;
    }
}

