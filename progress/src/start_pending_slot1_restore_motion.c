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

/* Per-level record in gLevels[] (0x34 bytes); +8 is the stage mode. */
typedef struct {
    u8 pad00[8];
    s16 mode;
    u8 pad0A[0x2A];
} SlotRestoreLevelEntry;

s32 start_motion();
s32 init_effect_channel();
s32 func_802CE040();
extern SlotRestoreLevelEntry gLevels[];
extern s32 gLevelId;
extern char gCameraMotion[];
extern char gCamera[];
extern s32 gSlotRestoreMotionPending;

/**
 * Handles a pending slot-1 restore: when update_actor_slot_input restored the
 * second actor slot (without D-up held) it set gSlotRestoreMotionPending.
 * This clears that flag, resets effect channel 1, and starts the matching
 * camera motion in slot 1 -- 0xCB when the level's stage mode is 0, else 0xD1.
 */
void start_pending_slot1_restore_motion(void) {
    if (gSlotRestoreMotionPending != 0) {
        gSlotRestoreMotionPending = 0;
        init_effect_channel(1, 0);
        if (gLevels[gLevelId].mode == 0) {
            start_motion(gCamera, gCameraMotion, 0xCB, 0xA, 0x28, 1);
        } else {
            start_motion(gCamera, gCameraMotion, 0xD1, 0xA, 0x28, 1);
        }
    }
}
