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

s32 init_stream_reader(s32, M2C_UNK);                    /* extern */
M2C_UNK close_stream(s32);                         /* extern */
s32 stream_read_u32(s32);                             /* extern */

/**
 * Opens a stream on archive entry entryId and returns it once its first u32 equals magic; otherwise
 * closes it and retries (up to 99 tries). Falls off the end if none matches. load_model_from_archive
 * uses it with magic 0x4E534B32 ('NSK2') to locate the aux record.
 */
s32 find_archive_stream_by_magic(s32 archive, M2C_UNK entryId, s32 magic) {
    u32 i = 1;
    s32 stream;

    for (;;) {
        stream = init_stream_reader(archive, entryId);
        if (stream_read_u32(stream) == magic) {
            return stream;
        }
        close_stream(stream);
        if (++i >= 100) {
            break;
        }
    }
}

