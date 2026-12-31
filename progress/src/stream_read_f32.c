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

M2C_UNK read_stream_bytes(f32 *, M2C_UNK, M2C_UNK, s32); /* extern */

/**
 * Reads the next 4 bytes from a chunked asset stream as a single-precision float and returns it. Used
 * by the level/event/effect record loaders.
 */
f32 stream_read_f32(s32 stream) {
    f32 value;

    read_stream_bytes(&value, 4, 1, stream);
    return value;
}

