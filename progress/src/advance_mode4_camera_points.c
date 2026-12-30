typedef struct {
    char pad0[0x2F0];
    f32 pointA[3];
    f32 pointB[3];
    char pad1[0x18];
    f32 pointAVelocity[3];
    f32 pointBVelocity[3];
    f32 pointBTimer;
    f32 pointATimer;
} Mode4CameraState;
extern f32 gFrameDelta;
extern Mode4CameraState gScriptQueueState;

/**
 * Advances the mode-4 camera's two scripted points (pointA at +0x2F0 and
 * pointB at +0x2FC in the camera state) by velocity * frame delta for as
 * long as each point's timer stays positive, then decrements both timers
 * unconditionally. PointB (timer at +0x338, velocity at +0x32C) is advanced
 * first, then pointA (timer at +0x33C, velocity at +0x320). Called from
 * dispatch_camera_update mode 4 before it aims the camera from pointA to
 * pointB and copies pointA into the camera position.
 */
void advance_mode4_camera_points(void) {
    Mode4CameraState *state = &gScriptQueueState;
    if (state->pointBTimer > 0.0f) {
        state->pointB[0] += state->pointBVelocity[0] * gFrameDelta;
        state->pointB[1] += state->pointBVelocity[1] * gFrameDelta;
        state->pointB[2] += state->pointBVelocity[2] * gFrameDelta;
    }
    state->pointBTimer -= gFrameDelta;
    if (state->pointATimer > 0.0f) {
        state->pointA[0] += state->pointAVelocity[0] * gFrameDelta;
        state->pointA[1] += state->pointAVelocity[1] * gFrameDelta;
        state->pointA[2] += state->pointAVelocity[2] * gFrameDelta;
    }
    state->pointATimer -= gFrameDelta;
}
