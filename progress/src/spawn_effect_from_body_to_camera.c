extern u8 *gBody;
extern u8 gCamera[];
extern u8 *gActor;
extern s32 D_217A8C;
s32 random_next(void);
void transform_vector(f32 a0, f32 a1, f32 a2, f32 *a3, u8 *a4);
f32 clamp_f32_symmetric(f32 a0);
void spawn_effect_at(f32 *a0, f32 *a1, void *a2, s32 a3, s32 a4, s32 a5);

/**
 * Spawns effect D_217A8C flying from the body toward the camera. The spawn
 * point ([0]=x, [1]=y, [2]=z) is 90 units along the body's local axis
 * (transform_vector through the matrix at gBody+0x34), moved to the body's
 * position (floats at +0x24/+0x28/+0x2C) and raised by the ROM height
 * constant at 0x2155FC. The direction is camera-minus-body plus a random
 * spread: x and y get (random_next() % 60) + 1 minus the ROM centre constant
 * at 0x215600, z gets the negated x spread, and y is clamped symmetric.
 * The actor byte at gActor+0x40 is passed as the spawn id argument. The
 * *(f32 *)0x2155FC and *(f32 *)0x215600 reads are genuine ROM constants
 * kept as absolute addresses. Sibling of func_8028F8E0, which uses
 * different constants and effect definition.
 */
void spawn_effect_from_body_to_camera(void) {
    f32 spawnPosition[3];
    f32 velocity[3];
    f32 spreadXRaw;
    f32 spreadX;
    f32 spreadCentre;
    s32 spreadYRaw;
    s16 spreadRange;
    f32 spreadY;
    u8 *camera;
    f32 heightOffset;

    spreadRange = 60;
    transform_vector(0.0f, 0.0f, 90.0f, spawnPosition, gBody + 0x34);
    spawnPosition[0] += *(f32 *)(gBody + 0x24);
    heightOffset = *(f32 *)0x2155FC;
    spawnPosition[1] += *(f32 *)(gBody + 0x28) + heightOffset;
    spawnPosition[2] += *(f32 *)(gBody + 0x2C);
    spreadXRaw = (f32)(((s32)random_next() % (s32)spreadRange) + 1);
    spreadYRaw = random_next() % spreadRange;
    spreadCentre = *(f32 *)0x215600;
    spreadX = spreadXRaw - spreadCentre;
    camera = gCamera;
    velocity[0] = (*(f32 *)(camera + 0x24) - *(f32 *)(gBody + 0x24)) + spreadX;
    spreadY = (f32)(spreadYRaw + 1);
    spreadY -= spreadCentre;
    velocity[1] = ((*(f32 *)(camera + 0x28) - *(f32 *)(gBody + 0x28)) - heightOffset) + spreadY;
    velocity[2] = (*(f32 *)(camera + 0x2C) - *(f32 *)(gBody + 0x2C)) - spreadX;
    velocity[1] = clamp_f32_symmetric(velocity[1]);
    spawn_effect_at(spawnPosition, velocity, &D_217A8C, 0, 1, gActor[0x40]);
}
