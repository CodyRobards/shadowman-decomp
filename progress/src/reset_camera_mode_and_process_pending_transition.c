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

M2C_UNK process_pending_level_transition(s32);                         /* extern */
extern s32 gPendingTransitionIndex;
extern s32 gCameraModeIndex;

/**
 * Resets the camera to mode 0 and then processes the pending level transition selected in
 * gPendingTransitionIndex (-1 when nothing is pending, in which case the callee just clears it).
 * Called from the main per-frame update, which checks gNextLevelId afterwards.
 */
void reset_camera_mode_and_process_pending_transition(void) {
    gCameraModeIndex = 0;
    process_pending_level_transition(gPendingTransitionIndex);
}

