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

void *mem_block_alloc_zeroed();
s32 init_stream_reader();
s32 close_stream();
s32 read_stream_bytes();
s32 stream_read_u32();

typedef struct { unsigned short recordCount; unsigned char pad_2[2]; void *indexArray; unsigned short secondHeaderValue; } __repair_record_temp_s4;
/**
 * Loader callback dispatched through a resource table. Opens the stream for the request's resource
 * entry, skips the first word, then reads the record count and a second header value. It allocates the
 * twelve-byte header (stored back into the request), an array of record pointers and the 64-byte
 * records themselves, fills the pointer array (reading and discarding one u16 per record), then reads
 * each record's fields from the stream before closing it.
 */
void load_stream_record_table(void *request) {
    u16 recordCount;
    u16 secondHeaderValue;
    u16 discardedEntryValue;
    s32 stream;
    s32 entryIndex;
    s32 countCopy;
    u16 entryCounter;

    u16 *temp_s0_2;
    void *indexArray;
    void *temp_s4;
    void *records;


    temp_s4 = mem_block_alloc_zeroed(0xC, 2, 0);
    stream = init_stream_reader(M2C_FIELD(request, s32 *, 0x10), M2C_FIELD(request, s16 *, 0x14));
    stream_read_u32((entryCounter = 0, stream));
    read_stream_bytes(&recordCount, 2, 1, stream);
    ((__repair_record_temp_s4*)temp_s4)->recordCount = recordCount;
    read_stream_bytes(&secondHeaderValue, 2, 1, stream);
    ((__repair_record_temp_s4*)temp_s4)->secondHeaderValue = secondHeaderValue;
    indexArray = mem_block_alloc_zeroed(recordCount * 4, 2, 0);
    records = mem_block_alloc_zeroed(recordCount << 6, 2, 0);
    ((__repair_record_temp_s4*)temp_s4)->indexArray = indexArray;
    if (recordCount != 0) {
        do {
            read_stream_bytes(&discardedEntryValue, 2, 1, stream);
            entryIndex = entryCounter & 0xFFFF;
            entryCounter += 1;
            *(s32 *)((entryIndex * 4) + indexArray) = records + (entryIndex << 6);
        } while ((u32) (entryCounter & 0xFFFF) < recordCount);
        entryCounter = 0;
        if ((countCopy = recordCount) != 0) {
do {
                read_stream_bytes((records + ((entryCounter & 0xFFFF) << 6)), 2, 1, stream);
                read_stream_bytes((records + ((entryCounter & 0xFFFF) << 6)) + 4, 4, 1, stream);
                read_stream_bytes((records + ((entryCounter & 0xFFFF) << 6)) + 8, 4, 1, stream);
                read_stream_bytes((records + ((entryCounter & 0xFFFF) << 6)) + 0xC, 4, 1, stream);
                read_stream_bytes((records + ((entryCounter & 0xFFFF) << 6)) + 0x10, 4, 1, stream);
                read_stream_bytes((records + ((entryCounter & 0xFFFF) << 6)) + 0x14, 4, 1, stream);
                read_stream_bytes((records + ((entryCounter & 0xFFFF) << 6)) + 0x18, 4, 1, stream);
                read_stream_bytes((records + ((entryCounter & 0xFFFF) << 6)) + 0x1C, 4, 1, stream);
                read_stream_bytes((records + ((entryCounter & 0xFFFF) << 6)) + 0x20, 4, 1, stream);
                read_stream_bytes((records + ((entryCounter & 0xFFFF) << 6)) + 0x24, 4, 1, stream);
                read_stream_bytes((records + ((entryCounter & 0xFFFF) << 6)) + 0x28, 4, 1, stream);
                read_stream_bytes((records + ((entryCounter & 0xFFFF) << 6)) + 0x2C, 4, 1, stream);
                read_stream_bytes((records + ((entryCounter & 0xFFFF) << 6)) + 0x30, 4, 1, stream);
                read_stream_bytes((records + ((entryCounter & 0xFFFF) << 6)) + 0x34, 4, 1, stream);
                read_stream_bytes((records + ((entryCounter & 0xFFFF) << 6)) + 0x38, 4, 1, stream);
                read_stream_bytes((records + ((entryCounter & 0xFFFF) << 6)) + 0x3C, 4, 1, stream);
                entryCounter += 1;
            } while ((u32) (entryCounter & 0xFFFF) < recordCount);
        }
    }
    M2C_FIELD(request, void **, 8) = temp_s4;
    close_stream(stream);
}
