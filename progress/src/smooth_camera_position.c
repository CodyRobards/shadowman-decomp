extern f32 gCameraPosRate;

/* Plain 3-float vector. */
typedef struct {
    f32 x, y, z;
} CameraVec3;

/* Slice of the camera state at gScriptQueueState that this step uses:
 *   position        +0x1E8 current camera position (the vec3
 *                   dispatch_camera_update reads as its from-position)
 *   targetPosition  +0x1F4 position to ease toward */
typedef struct {
    u8 pad00[0x1E8];
    CameraVec3 position;
    CameraVec3 targetPosition;
} CameraPositionState;

extern CameraPositionState gScriptQueueState;

/**
 * Ease the camera position toward its target position: each component of
 * position (+0x1E8) moves by (target - current) / gCameraPosRate, so the
 * camera closes a fixed fraction of the remaining distance per update.
 * The position analogue of smooth_camera_angles; dispatch_camera_update
 * calls the two back to back in modes 0, 1 and 3.
 */
void smooth_camera_position(void) {
    CameraPositionState *state = &gScriptQueueState;

    state->position.x = state->position.x + (state->targetPosition.x - state->position.x) / gCameraPosRate;
    state->position.y = state->position.y + (state->targetPosition.y - state->position.y) / gCameraPosRate;
    state->position.z = state->position.z + (state->targetPosition.z - state->position.z) / gCameraPosRate;
}
