extern f32 *gCurrentContactPlane;
extern f64 fabs(f64);
void add_camera_shake(f32, void *, s32, s32);

/**
 * One-shot contact camera shake: if the object's shake state is enabled (==1) and not yet triggered, a
 * current contact plane exists whose |x| exceeds the ROM threshold at 0x2031D8, and the object's
 * pointed-to type value is in [15,20], it calls add_camera_shake (kind 8, at the object's position)
 * and marks the state triggered.
 */
void maybe_shake_camera_on_contact_plane(void *holder) {
    char *object = *(char **)((char *)holder + 8);
    char *shakeState = *(char **)(object + 0x6C);
    s32 enabled = *(s32 *)shakeState;
    if (enabled == 1 && *(s32 *)(shakeState + 0xC) == 0 && gCurrentContactPlane != 0 &&
        *(f64 *)0x2031D8 < fabs((f64)*gCurrentContactPlane) &&
        (u32)(**(s32 **)(object + 0x68) - 0xF) < 6U) {
        add_camera_shake(*(f32 *)0x2031E0, object + 0x24, 8, -1);
        *(s32 *)(shakeState + 0xC) = enabled;
    }
}

