typedef struct { f32 x, y, z; } Vec3f;

typedef struct {
    u8 pad00[0xC];
    f32 vx, vy, vz;
    u8 pad18[0x1C];
    f32 mtx[3][3];
} Body;

void transform_vector(f32, f32, f32, void *, void *);
void update_object_rotation_matrix(void *);
void move_actor(f32, f32, f32, s32);
extern s32 gFrameTicks;
extern Body *gBody;

/**
 * Advances the body by `gFrameTicks` frames under the acceleration
 * (forceX, forceY, forceZ), first rotated into world space by the body's
 * rotation matrix. Each frame adds the rotated acceleration (scaled by
 * the constant at 0x2144BC) to the body velocity, damps the velocity by
 * `damping`, and accumulates it into the total displacement, which is
 * finally applied with move_actor(..., 0x60). The caller passes its
 * velocity vector and a damping factor of 0.93f.
 */
void integrate_body_velocity(f32 forceX, f32 forceY, f32 forceZ, f32 damping) {
    f32 vx, vy, vz;
    f32 totalMoveX, totalMoveY, totalMoveZ;
    Vec3f rotatedAccel;
    f32 frameCount;
    f32 frame;

    vx = gBody->vx;
    vy = gBody->vy;
    vz = gBody->vz;
    update_object_rotation_matrix(gBody);
    transform_vector(forceX, forceY, forceZ, &rotatedAccel, gBody->mtx);
    totalMoveZ = totalMoveX = totalMoveY = 0.0f;
    frameCount = gFrameTicks;
    for (frame = 0.0f; frame < frameCount; frame += 1.0f) {
        vx += rotatedAccel.x * *(f32 *)0x2144BC;
        vx *= damping;
        vy += rotatedAccel.y * *(f32 *)0x2144BC;
        vz += rotatedAccel.z * *(f32 *)0x2144BC;
        vz *= damping;
        vy *= damping;
        totalMoveX += vx;
        totalMoveY += vy;
        totalMoveZ += vz;
    }
    gBody->vx = vx;
    gBody->vy = vy;
    gBody->vz = vz;
    move_actor(totalMoveX, totalMoveY, totalMoveZ, 0x60);
}
