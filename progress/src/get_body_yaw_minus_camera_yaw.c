#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern void *gBody;
extern f32 gCameraYaw;

/**
 * Returns the body yaw (gBody rotation[1] at +0x1C) minus the camera yaw,
 * wrapped into [0, 360) with the ROM full-turn constants at 0x213FE0 and
 * 0x213FE4: a negative difference gets a full turn added, and a difference
 * past a full turn gets one subtracted. Called by
 * try_enter_actor_state_when_facing_camera_motion among the actor-facing
 * checks.
 */
f32 get_body_yaw_minus_camera_yaw(void) {
    f32 yawDifference;
    f32 fullTurn;

    yawDifference = ((ShadowmanActorBody *)gBody)->rotation[1] - gCameraYaw;
    if (yawDifference < 0.0f) {
        yawDifference += *(f32 *)0x213FE0;
    }
    fullTurn = *(f32 *)0x213FE4;
    if (fullTurn < yawDifference) {
        yawDifference -= fullTurn;
    }
    return yawDifference;
}
