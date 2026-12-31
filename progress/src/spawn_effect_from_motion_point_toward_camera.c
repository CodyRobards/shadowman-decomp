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
s32 random_next();
M2C_UNK transform_vector(f32, f32, f32, s32 *, void *);
M2C_UNK transform_motion_point(s32, s32, s32 *, M2C_UNK *);
f32 clamp_f32_symmetric(f32);
M2C_UNK spawn_effect_at(M2C_UNK *, f32 *, M2C_UNK *, M2C_UNK, s32, s32);
extern M2C_UNK D_2178AC;
extern void *gBody;
extern M2C_UNK gCamera;
extern s32 D_8007AF84;
extern void *gActor;

/**
 * Spawn effect D_2178AC at one of the actor's motion points, aimed
 * from the body toward the camera with random jitter.
 *
 * The spawn position is motion point `motionPoint` of the actor (the
 * caller passes 3 or 5) taken in world space by
 * transform_motion_point, starting from a zero local offset. The
 * direction is (camera position - body position) plus random offsets
 * in the range -(constant at 0x2143E4)..+(that constant): one random
 * value (1..60) is added to x and subtracted from z, a second random
 * value (1..60) is added to y after a height constant (at 0x2143E8)
 * is subtracted, and the y direction is then clamped to a symmetric
 * range by clamp_f32_symmetric. The effect entry id is the actor's
 * byte at +0x40, as in the other spawn helpers.
 *
 * Two quirks of the original are kept unchanged because the match
 * depends on them: `motionPoint` is reused to hold the second random
 * roll, and the transform_vector call below writes its result into
 * localVector, which is never read afterwards (the spawn position
 * used is spawnPosition from transform_motion_point).
 */
void spawn_effect_from_motion_point_toward_camera(s32 motionPoint) {
    char spawnPosition[0x10];
    s32 localVector[3];
    f32 effectDirection[3];
    f32 transformInput, directionY, randomXZ, randomXZCentered, centeringConstant;
    s32 unused_v1;
    s16 randomModulus;
    f32 *camera;
    f32 randomYCentered;
    localVector[0] = 0;
    localVector[1] = 0;
    localVector[2] = 0;
    transform_motion_point(D_8007AF84, motionPoint, localVector, spawnPosition);
    transformInput = *(f32 *)0x2143E0;
    transform_vector(transformInput, transformInput, 6.0f, localVector, gBody + 0x34);
    randomModulus = 60;
    randomXZ = (f32)((s32)(random_next() % randomModulus) + 1);
    motionPoint = (s32)(random_next() % randomModulus);
    centeringConstant = *(f32 *)0x2143E4;
    randomXZCentered = randomXZ - centeringConstant;
    camera = (f32 *)&gCamera;
    effectDirection[0] = (camera[9] - M2C_FIELD(gBody, f32 *, 0x24)) + randomXZCentered;
    randomYCentered = (f32)(motionPoint + 1) - centeringConstant;
    directionY = ((camera[10] - M2C_FIELD(gBody, f32 *, 0x28)) - *(f32 *)0x2143E8) + randomYCentered;
    effectDirection[1] = directionY;
    effectDirection[2] = (camera[11] - M2C_FIELD(gBody, f32 *, 0x2C)) - randomXZCentered;
    effectDirection[1] = clamp_f32_symmetric(directionY);
    spawn_effect_at(spawnPosition, effectDirection, &D_2178AC, 0, 1, (s32)M2C_FIELD(gActor, u8 *, 0x40));
}
