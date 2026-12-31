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

extern s32 gCameraSnapFrames;
extern s32 gCameraSlotCounter;
extern s32 gSavedCameraSlotCounter;
extern void *D_80075510;

/**
 * Arms a 2-frame camera snap, restores gCameraSlotCounter from gSavedCameraSlotCounter, and sets the
 * s16 at offset 0x16 of the shared state record pointed to by D_80075510 to 2.
 */
void arm_camera_snap_and_restore_slot_counter(void) {
    gCameraSnapFrames = 2;
    gCameraSlotCounter = gSavedCameraSlotCounter;
    M2C_FIELD(D_80075510, s16 *, 0x16) = 2;
}

