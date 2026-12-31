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

s32 stream_read_byte();

/**
 * Reads a big-endian 32-bit word from a chunked stream by assembling four stream_read_byte results,
 * first byte most significant. Used by the archive, model and sound loaders that consume
 * stream_read_byte.
 */
s32 stream_read_u32(s32 stream) {
    s32 byte2;
    s32 byte1;
    s32 byte0;

    byte0 = stream_read_byte() & 0xFF;
    byte1 = stream_read_byte(stream) & 0xFF;
    byte2 = stream_read_byte(stream) & 0xFF;
    return (stream_read_byte(stream) & 0xFF) + (byte2 << 8) + (byte1 << 0x10) + (byte0 << 0x18);
}

