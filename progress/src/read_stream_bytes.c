/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

/**
 * Reads count * elementSize bytes from a level stream into the dest buffer, one byte at a time via
 * stream_read_byte(stream), and returns elementSize. Used by the texture/model loaders to bulk-read
 * records; for example stream_read_f32 reads one 4-byte float this way (count=4, elementSize=1).
 */
s32 read_stream_bytes(s32 dest, s32 count, s32 elementSize, s32 stream) {
    u32 totalBytes;
    u32 index;

    index = 0;
    totalBytes = count * elementSize;
    if (totalBytes != 0) {
        do {
            *(s8 *)(dest + index) = stream_read_byte(stream);
            index += 1;
        } while (index < (count * elementSize));
    }
    return elementSize;
}

