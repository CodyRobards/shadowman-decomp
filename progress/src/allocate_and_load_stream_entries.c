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

void *mem_block_alloc_zeroed(s32, M2C_UNK, M2C_UNK);         /* extern */
M2C_UNK load_stream_entries(s32, s16, void *);            /* extern */

/**
 * Allocates an 8-byte entry-table header and an entryCount-sized array of 12-byte stream entries,
 * stores the count and array pointer in the header, writes the header into the streamed entry's table
 * slot, and loads the entries from the stream reader.
 */
void allocate_and_load_stream_entries(s32 reader, s16 entryCount, void **entryTableSlot) {
    void *entries;
    void *header;

    header = mem_block_alloc_zeroed(8, 2, 0);
    *entryTableSlot = header;
    entries = mem_block_alloc_zeroed(entryCount * 0xC, 2, 0);
    M2C_FIELD(header, s16 *, 0) = entryCount;
    M2C_FIELD(header, void **, 4) = entries;
    load_stream_entries(reader, entryCount, entries);
}

