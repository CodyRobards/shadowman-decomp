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

s32 random_next();                                /* extern */

/**
 * Picks one of two sound IDs at random: returns 0x153 if the low bit of the next random value is set,
 * otherwise 0x13F. Called through a table for random ambience/sound selection.
 */
s32 random_sound_id_0x153_or_0x13f(void) {

    if (random_next() & 1) {
        return 0x153;
    }
    return 0x13F;
}

