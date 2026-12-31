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

/* Motion definition at entry+0x10 (the object is_camera_within_motion_angle_limits
 * reads its angle targets from); the word at +0x44 is run through
 * lookup_paired_id_value before being compared with the actor slots. */
typedef struct {
    char pad00[0x44];
    s32 mappedIdSource;
} CameraMotionTarget;

/* Entry handed to this check: its motion definition is at +0x10. */
typedef struct {
    char pad00[0x10];
    CameraMotionTarget *motionTarget;
} CameraMotionEntry;

/* First two gActorSlots entries (0x10 bytes each, as in the sibling slot
 * lookup): only each entry's key word (+4) is compared here. */
typedef struct {
    s32 unk00;
    s32 key;
    s32 unk08;
    s32 unk0C;
} ActorSlotKeyEntry;

typedef struct {
    ActorSlotKeyEntry slots[2];
} ActorSlotKeys;

s32 is_camera_within_motion_angle_limits(CameraMotionEntry *);
s32 lookup_paired_id_value(s32);
extern M2C_UNK gActorSlots;

/**
 * Camera-motion gate for the active actor: returns 1 when the camera is
 * within this motion's angle limits and the motion's id source
 * (motionTarget+0x44, mapped through lookup_paired_id_value) equals the
 * key of either of the first two actor slots in gActorSlots (+4 / +0x14).
 * Returns 0 otherwise. Called through a table (no direct callers).
 */
s32 is_camera_motion_for_active_actor(CameraMotionEntry *motionEntry) {
    s32 result;
    s32 mappedId;

    result = 0;
    if ((is_camera_within_motion_angle_limits(motionEntry) == 1) && ((mappedId = lookup_paired_id_value(motionEntry->motionTarget->mappedIdSource), (((ActorSlotKeys *)&gActorSlots)->slots[0].key == mappedId)) || (result = 0, (((ActorSlotKeys *)&gActorSlots)->slots[1].key == mappedId)))) {
        result = 1;
    }
    return result;
}
