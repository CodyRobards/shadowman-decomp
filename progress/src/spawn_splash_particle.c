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

typedef struct { unsigned char pad_0[12]; float size; float field_10; float field_14; unsigned char pad_18[52]; float scale; float duration; float life; } __repair_record_temp_v0;
/**
 * Spawns a splash particle at the given position (no velocity) using the
 * water particle template, then fills in its scale (+0x4C), duration
 * (+0x50) and life (+0x54) from ROM float constants (duration and life get
 * the same constant) and its size fields (+0xC/+0x10/+0x14) from three more
 * ROM constants. Called by update_water_effects when the camera crosses
 * the water surface; does nothing if the particle pool is empty.
 */
void spawn_splash_particle(s32 position) {
    f32 lifetime;
    void *particle;

    particle = spawn_particle(position, 0, gWaterParticleTemplate);
    if (particle != NULL) {
        lifetime = *(f32 *)0x21594C;
        ((__repair_record_temp_v0*)particle)->scale = (f32) *(f32 *)0x215948;
        ((__repair_record_temp_v0*)particle)->life = lifetime;
        ((__repair_record_temp_v0*)particle)->duration = lifetime;
        ((__repair_record_temp_v0*)particle)->size = (f32) *(f32 *)0x215950;
        ((__repair_record_temp_v0*)particle)->field_10 = (f32) *(f32 *)0x215954;
        ((__repair_record_temp_v0*)particle)->field_14 = (f32) *(f32 *)0x215958;
    }
}
