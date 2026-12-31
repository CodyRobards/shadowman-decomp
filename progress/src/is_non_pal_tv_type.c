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

extern s32 gOsTvType;

/**
 * Returns whether the console is not PAL: gOsTvType (libultra OS_TV type: 0 = PAL, 1 = NTSC, 2 = MPAL)
 * compared against 0. init_game_mode branches on it to pick the PAL menu offset (+0x140) versus the
 * NTSC/MPAL ones.
 */
s32 is_non_pal_tv_type(void) {
    return gOsTvType != 0;
}

