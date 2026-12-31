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

extern s32 gSecondCameraSlotFlag;
extern s32 gCameraSnapFrames;
extern s32 gCameraSlotCounter;
extern s32 gSavedCameraSlotCounter;
extern s32 gCameraSlotSelection;

/**
 * Select the second camera slot: mark it active (gSecondCameraSlotFlag = 1), set the camera slot
 * selection to 1, start a 2-frame camera snap (gCameraSnapFrames = 2), and restore the current camera
 * value gCameraSlotCounter from its saved counterpart gSavedCameraSlotCounter. Called by select_both_camera_slots and
 * reset_both_camera_slots_and_restore_actors alongside select_first_camera_slot, which does the same
 * setup with its own flag and selection 0.
 */
void select_second_camera_slot(void) {
    gSecondCameraSlotFlag = 1;
    gCameraSlotSelection = 1;
    gCameraSnapFrames = 2;
    gCameraSlotCounter = gSavedCameraSlotCounter;
}

