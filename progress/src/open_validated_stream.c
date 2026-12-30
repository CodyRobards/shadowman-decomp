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

s32 open_validated_stream(s32 arg0, s16 arg1) {
    s32 temp_v0;
    s32 var_v0;

    temp_v0 = init_stream_reader(arg0, arg1);
    var_v0 = temp_v0;
    if ((temp_v0 != 0) && ((stream_read_u32(temp_v0) != 0x4565326F) || (var_v0 = temp_v0, (stream_read_u32(temp_v0) != 0x76303034)))) {
        close_stream(temp_v0);
        var_v0 = 0;
    }
    return var_v0;
}

