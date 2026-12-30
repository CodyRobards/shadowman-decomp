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

void *spawn_particle(M2C_UNK *, M2C_UNK, M2C_UNK *); /* extern */
extern u16 gScreenWidth;
extern u16 gScreenHeight;
extern M2C_UNK gParticleVelBase;
extern M2C_UNK gCenterScreenParticleTemplate;

typedef struct { f32 __repair_v[3]; } __repair_vec3;
typedef struct { float field_0; float field_4; float field_8; unsigned char pad_C[68]; float field_50; float field_54; int field_58; unsigned char pad_5C[16]; int field_6C; unsigned char pad_70[2]; unsigned char field_72; } __repair_record_temp_v0;
/**
 * Spawns a particle centred on screen: allocates one with the centre-screen template, sets its
 * position to (gScreenWidth/2, gScreenHeight/2, ROM constant at 0x215E6C), copies that position to
 * +0xC, sets kind 0x22 at +0x6C and frame 0 at +0x58, sets both size fields (+0x50/+0x54) to the
 * default size constant at 0x215E70, and sets flag bit 8 at +0x72. Returns the particle or NULL.
 */
void *spawn_center_screen_particle(void) {
    f32 defaultSize;
    void *particle;

    particle = spawn_particle(&gParticleVelBase, 0, &gCenterScreenParticleTemplate);
    if (particle != NULL) {
        ((__repair_record_temp_v0*)particle)->field_0 = (f32) ((u16) gScreenWidth >> 1);
        ((__repair_record_temp_v0*)particle)->field_4 = (f32) ((u16) gScreenHeight >> 1);
        defaultSize = *(f32 *)0x215E70;
        ((__repair_record_temp_v0*)particle)->field_8 = (f32) *(f32 *)0x215E6C;
        (*(__repair_vec3 *) ((s8 *) (particle) + 0xC)) = (*(__repair_vec3 *) ((s8 *) (particle) + 0));
        ((__repair_record_temp_v0*)particle)->field_6C = 0x22;
        ((__repair_record_temp_v0*)particle)->field_58 = 0;
        ((__repair_record_temp_v0*)particle)->field_50 = defaultSize;
        ((__repair_record_temp_v0*)particle)->field_54 = defaultSize;
        ((__repair_record_temp_v0*)particle)->field_72 = (u8) (M2C_FIELD(particle, const u8 *, 0x72) | 8);
    }
    return particle;
}

