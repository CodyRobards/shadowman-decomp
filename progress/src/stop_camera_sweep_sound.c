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

M2C_UNK stop_sound(s32);                         /* extern */
extern s32 gCameraSweepSoundNode;

/**
 * Stops the camera-sweep sound: calls stop_sound on gCameraSweepSoundNode, the sound node handle saved
 * by update_camera_sweep_task after play_sound_at(..., 0x145). Reached from execute_script_command's
 * 0x1C script opcode; stop_sound tolerates a NULL handle.
 */
void stop_camera_sweep_sound(void) {
    stop_sound(gCameraSweepSoundNode);
}

