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

M2C_UNK select_both_camera_slots();                            /* extern */
extern s32 gCameraSlotCounter;

/**
 * Guarded, table-dispatched wrapper: when gCameraSlotCounter is at least 3, calls
 * select_both_camera_slots (which restores the saved slot counter and re-selects both camera slots for
 * a 2-frame snap); otherwise does nothing.
 */
void select_both_camera_slots_when_counter_at_least_3(void) {
    if (gCameraSlotCounter >= 3) {
        select_both_camera_slots();
    }
}

