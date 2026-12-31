/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

M2C_UNK restore_slot_actors(M2C_UNK);                     /* extern */
M2C_UNK select_first_camera_slot();                       /* extern */
M2C_UNK select_second_camera_slot();                      /* extern */
extern s32 gCameraSnapFrames;
extern s32 gCameraSlotCounter;
extern s32 gSavedCameraSlotCounter;

/**
 * Reset both camera slots and restore their actors.
 *
 * Starts a 2-frame camera snap (gCameraSnapFrames = 2) and copies
 * gSavedCameraSlotCounter into gCameraSlotCounter (the current slot value taking the saved/
 * pending one; the pair is left unnamed as their exact roles are not
 * yet established), then selects the first and then the second camera
 * slot (each repeats the snap setup with its own slot flag/selection),
 * and finally restores both slot actors with flag 1. The preceding
 * sibling select_both_camera_slots performs the same reset without the restore.
 */
void reset_both_camera_slots_and_restore_actors(void) {
    gCameraSnapFrames = 2;
    gCameraSlotCounter = gSavedCameraSlotCounter;
    select_first_camera_slot();
    select_second_camera_slot();
    restore_slot_actors(1);
}
