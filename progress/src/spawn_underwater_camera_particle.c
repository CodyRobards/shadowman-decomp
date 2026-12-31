f32 random_scaled(f32);
int transform_motion_point(void *, s32, f32 *, f32 *);
s32 is_camera_underwater();
void spawn_particle_at_position(f32 *, f32, f32, f32);
extern s32 D_80072BD4;
extern char gCameraMotion;

/**
 * If the camera is underwater, spawn a particle at the camera-motion origin: transform the (0,0,0)
 * point by the current camera motion (D_80072BD4), raise its Y by the ROM float at 0x20E1A0, and spawn
 * with scales 4.5 and 8.0 plus a randomized third scale (random_scaled(scaleBase)+scaleBase, scaleBase
 * from 0x20E1A4). Called through a pointer, so it has no direct callers.
 */
void spawn_underwater_camera_particle(void) {
    f32 originPoint[3];
    f32 particlePos[3];
    f32 scaleBase;
    f32 zero;

    if (is_camera_underwater() == 1) {
        zero = 0.0f;
        originPoint[2] = zero;
        originPoint[1] = zero;
        originPoint[0] = zero;
        transform_motion_point(&gCameraMotion, D_80072BD4, originPoint, particlePos);
        scaleBase = *(f32 *)0x20E1A4;
        particlePos[1] += *(f32 *)0x20E1A0;
        spawn_particle_at_position(particlePos, 4.5f, 8.0f, random_scaled(scaleBase) + scaleBase);
    }
}

