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

M2C_UNK update_camera_texture(M2C_UNK);                     /* extern */

/**
 * Table-dispatched cursor handler (no direct callers; siblings read a word at cursor+4 and return
 * cursor+8): refreshes the camera texture bank without forcing a reload, then returns cursor+4,
 * consuming one word.
 */
s32 update_camera_texture_and_advance_cursor(s32 cursor) {
    update_camera_texture(0);
    return cursor + 4;
}

