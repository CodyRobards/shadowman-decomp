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

s32 alloc_zeroed_block(s32, M2C_UNK, M2C_UNK);           /* extern */
M2C_UNK unpack_archive_entry_sync(M2C_UNK, s32, s32, M2C_UNK *); /* extern */
s32 asset_length();                                /* extern */
extern M2C_UNK gEntryUnpackReplyQueue;

/**
 * Allocates a zeroed block sized by asset_length(archive, entryId) (pool 3), queues a synchronous
 * unpack of that archive entry into it, and returns the buffer address.
 */
s32 alloc_and_unpack_archive_entry(s32 arg0, M2C_UNK arg1) {
    s32 temp_v0;

    temp_v0 = alloc_zeroed_block(asset_length(), 3, 0);
    unpack_archive_entry_sync(arg1, temp_v0, arg0, &gEntryUnpackReplyQueue);
    return temp_v0;
}

