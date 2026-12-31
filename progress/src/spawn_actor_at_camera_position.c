extern void spawn_actor(s32 *, f32 *, u8, s32, s32, s32);
extern u8 D_8002C971;
extern s32 gCamera[];

typedef struct { s32 a, b, c; } Words3;

/**
 * Spawns an actor at the camera's current position (the three words at
 * gCamera+0x24) with zero rotation. The actor type is the byte at
 * 0x8002C971, part of the small parameter block the neighbouring action
 * wrappers also read; no flags, script or tail argument are passed.
 */
void spawn_actor_at_camera_position(void) {
    s32 cameraPosition[3];
    f32 zeroRotation[3];
    f32 zero = 0.0f;
    Words3 *camera = (Words3 *)gCamera;

    *(Words3 *)cameraPosition = *(Words3 *)((s32 *)camera + 9);
    zeroRotation[2] = zero;
    zeroRotation[1] = zero;
    zeroRotation[0] = zero;
    spawn_actor(cameraPosition, zeroRotation, D_8002C971, 0, 0, 0);
}
