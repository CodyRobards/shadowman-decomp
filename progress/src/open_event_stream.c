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

s32 init_stream_reader();
s32 close_stream();
s32 stream_read_u32();

/**
 * Opens an archive entry as a stream with init_stream_reader, then validates its two big-endian magic
 * words: 0x45657674 ("Eevt") followed by 0x76303032 ("v002"). If opening fails or either magic
 * differs, it closes the stream and returns 0; otherwise it returns the stream, positioned just past
 * the magics for the caller (load_event_records_from_stream) to read event records from.
 */
s32 open_event_stream(s32 archive, s16 entryIndex) {
    s32 stream;
    s32 result;

    stream = init_stream_reader(archive, entryIndex);
    result = stream;
    if ((stream != 0) && ((stream_read_u32(stream) != 0x45657674) || (result = stream, (stream_read_u32(stream) != 0x76303032)))) {
        close_stream(stream);
        result = 0;
    }
    return result;
}

