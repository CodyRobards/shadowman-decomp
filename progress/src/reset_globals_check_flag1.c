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

s32 flag_is_set(M2C_UNK);                         /* extern */
extern s32 D_8002DC98;
extern f32 D_8002DCB0;

/**
 * Resets two effect-overlay globals and reports flag 1: stores 0 to s32 D_8002DC98 and the ROM float
 * at 0x21A05C to f32 D_8002DCB0 (each global is used only by this function, so their wider roles are
 * not yet identified), then returns 1 when flag_is_set(1) is false and 0 when flag 1 is set. Sits
 * between the effect selectors in the effects unit and is reached through a pointer/table rather than
 * a direct call.
 */
s32 reset_globals_check_flag1(void) {
    D_8002DC98 = 0;
    D_8002DCB0 = *(f32 *)0x21A05C;
    return flag_is_set(1) == 0;
}

