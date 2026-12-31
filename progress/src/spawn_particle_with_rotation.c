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

s32 get_particle_frame_count(s32);                             /* extern */
void *spawn_particle(M2C_UNK, M2C_UNK *, M2C_UNK *); /* extern */
extern M2C_UNK gParticleVelBase;
extern M2C_UNK D_80036C80;

typedef struct { s32 w[3]; } __repair_words3;
typedef struct { unsigned char pad_0[76]; float field_4C; float field_50; float field_54; int field_58; float field_5C; unsigned char pad_60[12]; int field_6C; } __repair_record_temp_v0;
/**
 * Spawn a particle with an explicit rotation: allocates one via spawn_particle at position with the
 * shared velocity base gParticleVelBase and D_80036C80 type data, then sets texture id (+0x6C,
 * field_6C), duration/life (+0x50/+0x54, field_50/field_54) to the texture's frame count, clears frame
 * (+0x58, field_58), sets scale (+0x4C, field_4C) and drag (+0x5C, field_5C) from the constant at
 * 0x215A88, and copies the rotation triple to +0x24. Returns the particle or NULL if the pool was
 * empty; the sweep-contact handler passes position, contact-derived rotation angles and a computed
 * scale.
 */
void *spawn_particle_with_rotation(s32 textureId, M2C_UNK position, void *rotation, f32 scale) {
    f32 frameCount;
    void *particle;

    particle = spawn_particle(position, &gParticleVelBase, &D_80036C80);
    if (particle != NULL) {
        ((__repair_record_temp_v0*)particle)->field_6C = textureId;
        frameCount = (f32) get_particle_frame_count(textureId);
        ((__repair_record_temp_v0*)particle)->field_50 = frameCount;
        ((__repair_record_temp_v0*)particle)->field_54 = frameCount;
        ((__repair_record_temp_v0*)particle)->field_58 = 0;
        ((__repair_record_temp_v0*)particle)->field_4C = scale;
        ((__repair_record_temp_v0*)particle)->field_5C = (f32) *(f32 *)0x215A88;
        M2C_FIELD(particle, __repair_words3 *, 0x24) = *(__repair_words3 *) ((s8 *) rotation + 0x0);
    }
    return particle;
}

