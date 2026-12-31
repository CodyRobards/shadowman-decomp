struct S { char pad[0x1C]; f32 f; };
extern struct S *gBody;

/**
 * Adds yawDelta to the body yaw float at gBody+0x1C (the f field of the local struct S, i.e.
 * ShadowmanActorBody rotation[1]), wraps it once back into range using the ROM float constants at
 * 0x213F88 (added when negative) and 0x213F8C (subtracted when yaw exceeds it), and stores it back.
 */
void turn_body_yaw(f32 yawDelta) {
    struct S *body = gBody;
    f32 yaw;
    yaw = body->f;
    yaw += yawDelta;
    if (yaw < 0.0f) {
        yaw += *(f32 *)0x213F88;
    }
    if (*(f32 *)0x213F8C < yaw) {
        yaw -= *(f32 *)0x213F8C;
    }
    body->f = yaw;
}

