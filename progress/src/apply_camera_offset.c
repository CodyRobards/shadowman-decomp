extern f32 gFrameDelta;
extern f32 gEffectDelta;
extern char gCameraOffsetMatrix[];
extern s32 gCameraOffsetTimerX;
extern s32 gCameraOffsetTimerY;
extern s32 gCameraOffsetTimerZ;
extern f32 gCameraOffsetX;
extern f32 gCameraOffsetY;
extern f32 gCameraOffsetZ;
extern f32 gEffectFrameTimes[];

void transform_vector_by_matrix(f32, f32, f32, f32 *, void *);

/**
 * Applies the timed camera offset (rotated by gCameraOffsetMatrix, scaled by gEffectDelta) to the
 * target camera position, then counts down the per-axis offset timers, zeroing each offset component
 * when its timer expires.
 */
void apply_camera_offset(s32 unusedArg0, s32 unusedArg1) {
    f32 rotatedOffset[3];
    f32 effectDelta;
    f32 *targetPosition;
    f32 offsetX;

    transform_vector_by_matrix(gCameraOffsetX, gCameraOffsetY, gCameraOffsetZ, &rotatedOffset[0], gCameraOffsetMatrix);
    offsetX = rotatedOffset[0];
    effectDelta = gEffectDelta;
    targetPosition = (f32 *)(gCameraOffsetMatrix - 0x254);
    targetPosition[0x1F4 / 4] += offsetX * effectDelta;
    targetPosition[0x1F8 / 4] += rotatedOffset[1] * effectDelta;
    targetPosition[0x1FC / 4] += rotatedOffset[2] * effectDelta;
    if (gCameraOffsetTimerX > 0) {
        gCameraOffsetTimerX = (s32)((f32)gCameraOffsetTimerX - gFrameDelta);
        if (gCameraOffsetTimerX <= 0) {
            gCameraOffsetX = 0.0f;
            gCameraOffsetTimerX = 0;
        }
    }
    if (gCameraOffsetTimerY > 0) {
        gCameraOffsetTimerY = (s32)((f32)gCameraOffsetTimerY - gFrameDelta);
        if (gCameraOffsetTimerY <= 0) {
            gCameraOffsetY = 0.0f;
            gCameraOffsetTimerY = 0;
        }
    }
    if (gCameraOffsetTimerZ > 0) {
        gCameraOffsetTimerZ = (s32)((f32)gCameraOffsetTimerZ - gFrameDelta);
        if (gCameraOffsetTimerZ <= 0) {
            gCameraOffsetZ = 0.0f;
            gCameraOffsetTimerZ = 0;
        }
    }
}

