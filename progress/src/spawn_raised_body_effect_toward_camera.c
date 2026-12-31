typedef struct { f32 x, y, z; } Vec3_80289890;
typedef struct { u8 pad[0x24]; f32 x, y, z; } Cam_80289890;
u32 random_next(void);
void transform_vector(f32, f32, f32, void *, void *);
void spawn_spin_particle(void *, void *, void *, s32, f32, f32, s32);
void spawn_effect_at(void *, void *, void *, s32, s32, s32);
extern s32 D_217AEC;
extern u8 *gBody;
extern Cam_80289890 gCamera;
extern u8 *gActor;

static inline s32 rnd_80289890(u16 n) {
    s32 r = random_next();
    return r % n + 1;
}

/**
 * Raised variant of spawn_body_effect_toward_camera: spawns a spin particle (0x14) 110 units forward
 * of the gBody origin plus the body position, with its Y raised by heightOffset (0x2151A4, also used
 * to rotate the particle by the body yaw at +0x1C); then spawns effect D_217AEC (entry gActor[0x40])
 * directed from the body toward the camera with random jitter.
 */
void spawn_raised_body_effect_toward_camera(void) {
    Vec3_80289890 pos;
    Vec3_80289890 vel;
    Vec3_80289890 rot;
    Vec3_80289890 dir;
    f32 zero;
    f32 heightOffset;
    f32 jitterA;
    f32 jitterB;

    rot.x = 0.0f;
    zero = rot.x;
    heightOffset = *(f32 *)0x2151A4;
    rot.y = *(f32 *)(gBody + 0x1C) - heightOffset;
    *(s32 *)&rot.z = 0;
    transform_vector(zero, zero, 110.0f, &pos, gBody + 0x34);
    pos.x += *(f32 *)(gBody + 0x24);
    pos.y += *(f32 *)(gBody + 0x28) + heightOffset;
    pos.z += *(f32 *)(gBody + 0x2C);
    vel.x = zero;
    vel.y = zero;
    vel.z = zero;
    spawn_spin_particle(&pos, &vel, &rot, 0x14, *(f32 *)0x2151A8, *(f32 *)0x2151A8, 0);
    jitterA = rnd_80289890(60);
    jitterB = rnd_80289890(60);
    jitterA -= *(f32 *)0x2151AC;
    jitterB -= *(f32 *)0x2151AC;
    dir.x = (gCamera.x - *(f32 *)(gBody + 0x24)) + (jitterA);
    dir.y = (gCamera.y - *(f32 *)(gBody + 0x28) - *(f32 *)0x2151B0) + (jitterB);
    dir.z = (gCamera.z - *(f32 *)(gBody + 0x2C)) - (jitterA);
    spawn_effect_at(&pos, &dir, &D_217AEC, 0, 1, gActor[0x40]);
}
