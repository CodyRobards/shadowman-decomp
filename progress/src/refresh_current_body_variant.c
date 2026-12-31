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

M2C_UNK refresh_body_variant(s32);                         /* extern */
extern s32 D_800458F0;
extern s32 gBody;

/**
 * If the shared flag word D_800458F0 is nonzero, refreshes the current
 * body's variant byte via refresh_body_variant(gBody) -- the timed
 * variant cycling used while the effect/ambience flag is on. When the
 * flag is clear it does nothing, leaving the body at variant 1. Reached
 * through a function table rather than a direct call.
 */
void refresh_current_body_variant(void) {
    if (D_800458F0 != 0) {
        refresh_body_variant(gBody);
    }
}
