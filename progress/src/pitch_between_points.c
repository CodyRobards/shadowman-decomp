/**
 * Returns the pitch from fromPoint to toPoint: the negated two-argument angle of (dy, horizontal
 * distance sqrt(dx*dx+dz*dz)) scaled by the ROM constant at 0x2023DC, wrapped by adding the ROM
 * constant at 0x2023E0 when negative. Used by update_actor_turning to aim an actor's pitch at a target
 * point.
 */
f32 pitch_between_points(f32 *fromPoint, f32 *toPoint) {
    f32 dx;
    f32 dz;
    f32 pitch;

    dx = toPoint[0] - fromPoint[0];
    dz = toPoint[2] - fromPoint[2];
    pitch = -(((f32 (*)(f32, f32))sqrtf)(toPoint[1] - fromPoint[1], sqrtf(dx * dx + dz * dz)) * *(f32 *)0x2023DC);
    if (pitch < 0.0f) {
        pitch += *(f32 *)0x2023E0;
    }
    return pitch;
}
