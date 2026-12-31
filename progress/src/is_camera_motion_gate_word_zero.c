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

extern s32 D_80075B18;

/**
 * Returns 1 when the gate word D_80075B18 (0x80075B18, camera-object BSS) is zero, else 0. Its only
 * caller, update_camera_motion_slots, runs every frame and only (re)starts camera motion slots when
 * this returns 1 and D_800458F0 is clear. The global keeps its D_ name: its exact field meaning is
 * unpinned (no writer found in searched functions).
 */
s32 is_camera_motion_gate_word_zero(void) {
    return D_80075B18 == 0;
}

