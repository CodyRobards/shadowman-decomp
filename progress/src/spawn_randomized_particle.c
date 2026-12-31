typedef struct { float x; float y; float z; unsigned char pad_C[24]; float rotX; float rotY; float rotZ; unsigned char pad_30[28]; float unk4C; unsigned char pad_50[8]; float unk58; unsigned char pad_5C[16]; int texture; unsigned char pad_70[3]; signed char state; } Rec;
f32 random_offset(f32);
f32 random_scaled(f32);
void *spawn_particle(s32, s32, s32 *);
extern s32 D_80036BF0;

/**
 * Spawns one particle (template data at D_80036BF0, no velocity) and scatters it: the position
 * copied from `position` is overwritten with random offsets scaled by the constant at 0x215914
 * (x/z centred on 0 via random_offset, y from random_scaled), and the rotation at +0x24 gets a
 * random offset per axis. It then stores that scale constant at +0x58, the constant at 0x215918
 * at +0x4C, sets texture 7 and state 0. The caller spawns ten of these into an emitter block.
 * Returns the particle, or NULL if the pool was empty.
 */
void *spawn_randomized_particle(s32 position) {
    f32 spread;
    Rec *particle = spawn_particle(position, 0, &D_80036BF0);
    if (particle != NULL) {
        spread = *(f32 *)0x215914;
        particle->y = random_scaled(spread);
        particle->x = random_offset(spread);
        particle->z = random_offset(spread);
        particle->rotX = random_offset(spread);
        particle->rotY = random_offset(spread);
        particle->rotZ = random_offset(spread);
        {
            f32 const4C = ((struct { f32 v; } *)0x215918)->v;
            particle->unk58 = spread;
            particle->state = 0;
            particle->texture = 7;
            particle->unk4C = const4C;
        }
    }
    return particle;
}
