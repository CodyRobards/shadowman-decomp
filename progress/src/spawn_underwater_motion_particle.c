f32 random_scaled(f32);
void *transform_motion_point(void *, s32, f32 *, void *);
s32 is_camera_underwater();
void *spawn_particle_at_position(void *, f32, f32, f32);
extern s32 D_80072BD0;
extern s32 gCameraMotion;

/**
 * If the camera is underwater, transforms the origin point by camera-motion entry D_80072BD0, offsets
 * the result's Y by a pool constant, and spawns a particle there (size 4.5, second parameter 8.0,
 * third parameter baseValue + random_scaled(baseValue) where baseValue is a pool constant).
 */
void spawn_underwater_motion_particle(void) {
    f32 originPoint[3];
    f32 particlePos[3];
    f32 baseValue;
    f32 zero;

    if (is_camera_underwater() == 1) {
        zero = 0.0f;
        originPoint[2] = zero;
        originPoint[1] = zero;
        originPoint[0] = zero;
        transform_motion_point(&gCameraMotion, D_80072BD0, originPoint, particlePos);
        baseValue = *(f32 *)0x20E19C;
        particlePos[1] += *(f32 *)0x20E198;
        spawn_particle_at_position(particlePos, 4.5f, 8.0f, random_scaled(baseValue) + baseValue);
    }
}

