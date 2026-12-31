extern s32 transform_vector(f32, f32, s32, f32 *, void *);
extern void spawn_particle_burst_at_position(f32 *);
extern f32 gCameraSweepPosition[3];
extern f32 gCameraSweepRotation[3];

/**
 * Stages a particle burst for the camera-sweep object (at task+8):
 * copies the sweep position into the object's position (+0x24) and the
 * sweep rotation into its rotation (+0x18), transforms the fixed offset
 * (constants at 0x2031A4/0x2031A8, z=0) by the object's matrix at +0x34,
 * adds the sweep position, and spawns the burst at the resulting point.
 */
void spawn_camera_sweep_particle_burst(void *task) {
    f32 burstPosition[3];
    char *obj = *(char **)((char *)task + 8);
    f32 offsetX = *(f32 *)0x2031A4;
    f32 offsetY = *(f32 *)0x2031A8;

    *(f32 *)(obj + 0x24) = gCameraSweepPosition[0];
    *(f32 *)(obj + 0x28) = gCameraSweepPosition[1];
    *(f32 *)(obj + 0x2C) = gCameraSweepPosition[2];
    *(f32 *)(obj + 0x18) = gCameraSweepRotation[0];
    *(f32 *)(obj + 0x1C) = gCameraSweepRotation[1];
    *(f32 *)(obj + 0x20) = gCameraSweepRotation[2];
    transform_vector(offsetX, offsetY, 0, burstPosition, obj + 0x34);
    burstPosition[0] += gCameraSweepPosition[0];
    burstPosition[1] += gCameraSweepPosition[1];
    burstPosition[2] += gCameraSweepPosition[2];
    spawn_particle_burst_at_position(burstPosition);
}
