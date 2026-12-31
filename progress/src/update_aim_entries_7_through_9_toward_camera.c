/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

/* Current actor node; only the aim-state pointer at +0x10C is used here. */
typedef struct ActorWithAimState {
    u8 pad00[0x10C];
    void *aimState;
} ActorWithAimState;

void update_aim_entry(s32 index, s32 mode, void *state, void *target, void *fallback, void *origin, f32 yawOffset);
extern ActorWithAimState *gActor;
extern ShadowmanActorBody *gBody;
extern f32 gCameraPos[3];
extern f32 gAimYawOffsetEntry7;
extern f32 gAimYawOffsetEntry8;
extern f32 gAimYawOffsetEntry9;

/**
 * Aims entries 7, 8 and 9 of the current actor's aim state at the camera
 * position, in update_aim_entry's aim mode (mode 1). Each entry gets its
 * own yaw offset (gAimYawOffsetEntry7/8/9, set to -90 by the caller
 * update_player_actor_behaviour), the actor body's rotation (+0x18) as the fallback
 * direction when there is no target, and the body's position (+0x24)
 * as the origin. The release-mode counterpart for the same entries is
 * func_802916D8.
 */
void update_aim_entries_7_through_9_toward_camera(void) {
    update_aim_entry(7, 1, gActor->aimState, gCameraPos, gBody->rotation, gBody->position, gAimYawOffsetEntry7);
    update_aim_entry(8, 1, gActor->aimState, gCameraPos, gBody->rotation, gBody->position, gAimYawOffsetEntry8);
    update_aim_entry(9, 1, gActor->aimState, gCameraPos, gBody->rotation, gBody->position, gAimYawOffsetEntry9);
}
