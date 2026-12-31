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

extern s32 gCameraSnapFrames;

/**
 * Script command handler (called through the dispatch table, like
 * start_busy_flag2_timer_script_command): load gCameraSnapFrames with the s32 operand at
 * scriptCursor+4 and return scriptCursor+8, the next script record. gCameraSnapFrames is the camera
 * snap counter update_active_camera reads; other code sets it to 1 when snapping the camera to an
 * actor.
 */
void *set_camera_snap_frames_script_command(void *scriptCursor) {
    gCameraSnapFrames = M2C_FIELD(scriptCursor, s32 *, 4);
    return scriptCursor + 8;
}

