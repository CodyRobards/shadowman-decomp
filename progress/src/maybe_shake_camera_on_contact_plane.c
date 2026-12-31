extern f32 *gCurrentContactPlane;
extern f64 fabs(f64);
void add_camera_shake(f32, void *, s32, s32);

typedef struct ShakeState {
    s32 enabled;
    u8 pad04[8];
    s32 triggered;
} ShakeState;

typedef struct ContactObject {
    u8 pad00[0x24];
    f32 position[3];
    u8 pad30[0x38];
    s32 *linkedInt;
    ShakeState *shakeState;
} ContactObject;

typedef struct ShakeHolder {
    u8 pad00[8];
    ContactObject *object;
} ShakeHolder;

/**
 * One-shot contact camera shake: if the object's shake state is enabled
 * (==1) and not yet triggered, a current contact plane exists whose |x|
 * exceeds the ROM threshold at 0x2031D8, and the integer linked from the
 * object is in [15,20], it calls add_camera_shake (kind 8, at the object's
 * position) and marks the shake state triggered.
 */
void maybe_shake_camera_on_contact_plane(ShakeHolder *holder) {
    ContactObject *object = holder->object;
    ShakeState *shakeState = object->shakeState;
    s32 enabled = shakeState->enabled;

    if (enabled == 1 && shakeState->triggered == 0 && gCurrentContactPlane != 0 &&
        *(f64 *)0x2031D8 < fabs((f64)*gCurrentContactPlane) &&
        (u32)(*object->linkedInt - 0xF) < 6U) {
        add_camera_shake(*(f32 *)0x2031E0, object->position, 8, -1);
        shakeState->triggered = enabled;
    }
}
