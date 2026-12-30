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

s32 setMem();
s32 sort_float_pairs();
s16 stream_read_s16();
s32 stream_read_u32();
f32 stream_read_f32();

void read_stream_record(void *arg0, s32 arg1) {
    setMem(arg0, 0, 0x50);
    M2C_FIELD(arg0, s32 *, 0) = stream_read_u32(arg1);
    M2C_FIELD(arg0, s32 *, 0x4C) = stream_read_u32(arg1);
    M2C_FIELD(arg0, s32 *, 0x2C) = (s32) stream_read_s16(arg1);
    M2C_FIELD(arg0, s32 *, 0x1C) = (s32) stream_read_s16(arg1);
    M2C_FIELD(arg0, f32 *, 0x20) = stream_read_f32(arg1);
    M2C_FIELD(arg0, f32 *, 0x24) = stream_read_f32(arg1);
    M2C_FIELD(arg0, f32 *, 0x28) = stream_read_f32(arg1);
    M2C_FIELD(arg0, f32 *, 4) = stream_read_f32(arg1);
    M2C_FIELD(arg0, f32 *, 0xC) = stream_read_f32(arg1);
    M2C_FIELD(arg0, f32 *, 0x14) = stream_read_f32(arg1);
    M2C_FIELD(arg0, f32 *, 8) = stream_read_f32(arg1);
    M2C_FIELD(arg0, f32 *, 0x10) = stream_read_f32(arg1);
    M2C_FIELD(arg0, f32 *, 0x18) = stream_read_f32(arg1);
    M2C_FIELD(arg0, s32 *, 0x30) = (s32) stream_read_s16(arg1);
    M2C_FIELD(arg0, s32 *, 0x34) = stream_read_u32(arg1);
    M2C_FIELD(arg0, s32 *, 0x38) = stream_read_u32(arg1);
    M2C_FIELD(arg0, s32 *, 0x3C) = stream_read_u32(arg1);
    M2C_FIELD(arg0, s32 *, 0x40) = stream_read_u32(arg1);
    M2C_FIELD(arg0, s32 *, 0x44) = stream_read_u32(arg1);
    M2C_FIELD(arg0, s32 *, 0x48) = stream_read_u32(arg1);
    sort_float_pairs(arg0 + 4);
}

