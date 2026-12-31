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

s32 set_mem();
s32 sort_float_pairs();
s16 stream_read_s16();
s32 stream_read_u32();
f32 stream_read_f32();

/**
 * Zeroes a 0x50-byte stream record, then reads its fields from the stream in scrambled order: word at
 * +0x00, word at +0x4C, s16s at +0x2C/+0x1C, three floats at +0x20..+0x28, six floats at +0x04..+0x18,
 * an s16 at +0x30 and six u32s at +0x34..+0x48. Finally sorts the three float pairs at +0x04 into
 * ascending order. Called by load_object_records, which uses +0x00 as flags, +0x30 as the (remapped)
 * record type and +0x34..+0x4C as seven values.
 */
void read_stream_record(void *record, s32 stream) {
    set_mem(record, 0, 0x50);
    M2C_FIELD(record, s32 *, 0) = stream_read_u32(stream);
    M2C_FIELD(record, s32 *, 0x4C) = stream_read_u32(stream);
    M2C_FIELD(record, s32 *, 0x2C) = (s32) stream_read_s16(stream);
    M2C_FIELD(record, s32 *, 0x1C) = (s32) stream_read_s16(stream);
    M2C_FIELD(record, f32 *, 0x20) = stream_read_f32(stream);
    M2C_FIELD(record, f32 *, 0x24) = stream_read_f32(stream);
    M2C_FIELD(record, f32 *, 0x28) = stream_read_f32(stream);
    M2C_FIELD(record, f32 *, 4) = stream_read_f32(stream);
    M2C_FIELD(record, f32 *, 0xC) = stream_read_f32(stream);
    M2C_FIELD(record, f32 *, 0x14) = stream_read_f32(stream);
    M2C_FIELD(record, f32 *, 8) = stream_read_f32(stream);
    M2C_FIELD(record, f32 *, 0x10) = stream_read_f32(stream);
    M2C_FIELD(record, f32 *, 0x18) = stream_read_f32(stream);
    M2C_FIELD(record, s32 *, 0x30) = (s32) stream_read_s16(stream);
    M2C_FIELD(record, s32 *, 0x34) = stream_read_u32(stream);
    M2C_FIELD(record, s32 *, 0x38) = stream_read_u32(stream);
    M2C_FIELD(record, s32 *, 0x3C) = stream_read_u32(stream);
    M2C_FIELD(record, s32 *, 0x40) = stream_read_u32(stream);
    M2C_FIELD(record, s32 *, 0x44) = stream_read_u32(stream);
    M2C_FIELD(record, s32 *, 0x48) = stream_read_u32(stream);
    sort_float_pairs(record + 4);
}

