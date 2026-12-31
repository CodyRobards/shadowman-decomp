extern s32 gFrameCounters;
extern void *gBody;

/**
 * Advances the current body's yaw (rotation[1] at +0x1C) by a per-frame turn amount scaled by the
 * frame counter, then wraps it back into 0..360 degrees.
 */
void turn_body_yaw_scaled(f32 yawTurnPerFrame) {
    f32 fullTurn;
    f32 var_fv0f;
    f32 yaw;

    yaw = ((f32 *)gBody)[7];
    yaw = yaw + (yawTurnPerFrame * (f32)((s32 *)&gFrameCounters)[1]);
    if (yaw < 0.0f) {
        yaw += *(f32 *)0x101F40;
    }
    fullTurn = *(f32 *)0x101F44;
    if (fullTurn < yaw) {
        yaw -= fullTurn;
    }
    ((f32 *)gBody)[7] = yaw;
}

