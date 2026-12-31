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

/**
 * Returns whether a chunked stream has been read to its end: the current read
 * position (+4) has reached or passed the stream length (+8), compared as
 * unsigned 32-bit values. Callers (e.g. seek_past_stream_magic, the archive
 * loaders) stop reading and fail/bail out when this is true.
 */
s32 stream_at_end(ChunkedStream *stream) {
    return (u32)stream->position >= (u32)stream->length;
}
