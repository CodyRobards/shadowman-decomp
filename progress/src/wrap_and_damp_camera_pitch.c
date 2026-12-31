extern void update_water_impulse();
extern f32 gFrameDelta;
extern struct { f32 pad[6]; f32 pitch; } gCamera;

/**
 * Raises the camera pitch (gCamera+0x18, the global also named gCameraPitch)
 * in fixed steps from the constant at 0x21875C until it reaches the threshold
 * at 0x218758, then damps it toward zero by gFrameDelta scaled by the constant
 * at 0x218760, and finally refreshes the water motion impulse. The threshold,
 * step and damping factor are unnamed ROM constants, kept as literals so the
 * loads stay absolute; the pitch is reached through the gCamera base plus its
 * 0x18 offset, as in the original.
 */
void wrap_and_damp_camera_pitch(void) {
    if (gCamera.pitch < *(f32 *)0x218758) {
        do {
            gCamera.pitch += *(f32 *)0x21875C;
        } while (gCamera.pitch < *(f32 *)0x218758);
    }
    gCamera.pitch = gCamera.pitch - gCamera.pitch * (gFrameDelta * *(f32 *)0x218760);
    update_water_impulse();
}
