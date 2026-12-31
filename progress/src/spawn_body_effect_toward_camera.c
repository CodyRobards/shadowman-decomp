typedef struct { f32 x, y, z; } Vec3_802896E0;
typedef struct { u8 pad[0x24]; f32 x, y, z; } Cam_802896E0;
s32 random_next(void);
void transform_vector(f32, f32, f32, void *, void *);
void spawn_spin_particle(void *, void *, void *, s32, f32, f32, s32);
void spawn_effect_at(void *, void *, void *, s32, s32, s32);
extern s32 D_217AEC;
extern u8 *gBody;
extern Cam_802896E0 gCamera;
extern u8 *gActor;

static inline s32 rnd_802896E0(u16 n) {
    return random_next() % n + 1;
}

/**
 * Spawns effects at the gBody body: a spin particle (object 0x14) at the point 110 units forward of
 * the body origin (+0x34 matrix) plus the body position, rotated by the body yaw at +0x1C; then an
 * effect (definition D_217AEC, entry gActor[0x40]) at the same position directed from the body toward
 * the camera position, with random jitter added to its direction components.
 */
void spawn_body_effect_toward_camera(void) {
    Vec3_802896E0 pos;
    Vec3_802896E0 vel;
    Vec3_802896E0 rot;
    Vec3_802896E0 dir;
    f32 jitterA;
    f32 jitterB;

    rot.x = 0.0f;
    rot.y = *(f32 *)(gBody + 0x1C) - *(f32 *)0x215190;
    rot.z = 0.0f;
    transform_vector(0.0f, 0.0f, 110.0f, &pos, gBody + 0x34);
    pos.x += *(f32 *)(gBody + 0x24);
    pos.y += *(f32 *)(gBody + 0x28) + *(f32 *)0x215194;
    pos.z += *(f32 *)(gBody + 0x2C);
    vel.x = 0.0f;
    vel.y = 0.0f;
    vel.z = 0.0f;
    spawn_spin_particle(&pos, &vel, &rot, 0x14, *(f32 *)0x215198, *(f32 *)0x215198, 0);
    jitterA = rnd_802896E0(60);
    jitterB = rnd_802896E0(60);
    jitterA -= *(f32 *)0x21519C;
    jitterB -= *(f32 *)0x21519C;
    dir.x = (gCamera.x - *(f32 *)(gBody + 0x24)) + jitterA;
    dir.y = ((gCamera.y - *(f32 *)(gBody + 0x28)) - *(f32 *)0x2151A0) + jitterB;
    dir.z = (gCamera.z - *(f32 *)(gBody + 0x2C)) - jitterA;
    spawn_effect_at(&pos, &dir, &D_217AEC, 0, 1, gActor[0x40]);
}
