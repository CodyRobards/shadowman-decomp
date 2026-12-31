/* One entry (0x38 bytes) of the camera-motion table at gCameraMotion+0x30:
 * only the flags word at +4 is read here (bit 1 = flag the slot). */
typedef struct { char pad[4]; u16 flags; char pad2[0x32]; } CameraMotionSlotEntry;
/* The camera-motion slot state at gCameraMotion (0x80075518): the first
 * and second slot entry indices at +0/+2 (-1 = none; 0x102/0x103 are the
 * excluded per-slot ids), the mode word at +0x1C (bit 2 skips this update;
 * the same word other code declares separately as gCameraMotionMode) and
 * the entry table pointer at +0x30. */
typedef struct {
    s16 firstEntry;
    s16 secondEntry;
    char pad[0x18];
    u16 mode;
    char pad2[0x12];
    CameraMotionSlotEntry *entries;
} CameraMotionSlots;
extern CameraMotionSlots gCameraMotion;
/* Per-frame camera-slot flags. They lie at +0x0C/+0x1C inside the
 * gActorSlots allocation (the camera update clears them as gActorSlots
 * words 3 and 7) but are kept as their own symbols here: folding them
 * into the gActorSlots struct changes register allocation (see the
 * accepted Shadowman SN64 note on overlapping globals). */
extern s32 gFirstCameraSlotFlag;
extern s32 gSecondCameraSlotFlag;
extern s32 gCameraSlotSelection;
void update_actor_slot_input(void);

/**
 * Unless camera-motion mode bit 2 is set, runs update_actor_slot_input and
 * then raises a per-slot camera flag for each slot whose camera-motion
 * entry (indexed by firstEntry/secondEntry, skipping -1 and the ids
 * 0x102/0x103) has flag bit 1 set, recording that slot (0, then 1 if both
 * qualify) in gCameraSlotSelection. The same flag/selection pair is set
 * directly by the slot camera-snap setters select_first_camera_slot/select_second_camera_slot.
 * Called from the camera update (update_camera_main) after the camera follow.
 */
void update_camera_motion_slot_flags(void) {
    if (!(gCameraMotion.mode & 4)) {
        update_actor_slot_input();
        if (gCameraMotion.firstEntry != -1 && gCameraMotion.firstEntry != 0x102 && (gCameraMotion.entries[gCameraMotion.firstEntry].flags & 2)) {
            gFirstCameraSlotFlag = 1;
            gCameraSlotSelection = 0;
        }
        if (gCameraMotion.secondEntry != -1 && gCameraMotion.secondEntry != 0x103 && (gCameraMotion.entries[gCameraMotion.secondEntry].flags & 2)) {
            gSecondCameraSlotFlag = 1;
            gCameraSlotSelection = 1;
        }
    }
}
