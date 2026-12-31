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

extern s32 D_8002D174;
extern f32 D_8002D178;
extern s32 D_8005277C;

/**
 * Reads the stored sound-position word D_8002D174 as an unsigned value (negative s32 gets the ROM
 * double at 0x201D70, i.e. 2^32, added in f64), multiplies by the reciprocal scale at D_8002D178,
 * truncates to s32 into *outPosition (the wave playback position; its caller then multiplies by 10),
 * and finally advances the stored word by the raw tick delta D_8005277C. Getter counterpart of
 * set_sound_position_scaled.
 */
void get_sound_position_scaled(s32 *outPosition) {
    f64 positionAsDouble;

    positionAsDouble = (f64) D_8002D174;
    if (D_8002D174 < 0) {
        positionAsDouble += *(f64 *)0x201D70;
    }
    *outPosition = (s32) ((f32) positionAsDouble * D_8002D178);
    D_8002D174 += D_8005277C;
}

