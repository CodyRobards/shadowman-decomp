/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 func_802DE974();

s32 func_802DD63C(void *arg0, void *arg1) {
    s32 sp10[16];
    s32 temp_a3;
    u8 temp_a3_2;
    s32 temp_v1;
    s32 var_a1;
    s32 var_s0;
    s32 var_s1;
    s32 var_v0;
    char *var_a2;
    u16 temp_a0;
    u32 temp_v1_2;
    void *temp_v0;
    void *var_v0_2;
    s32 temp;
  s32 temp_a3_2_copy;

    var_a1 = 0xFF;
    var_v0_2 = arg1 + 0xFF;
    do {
        M2C_FIELD(var_v0_2, s8 *, 0x101) = 0;
        var_a1 -= 1;
        var_v0_2 -= 1;
    } while (var_a1 >= 0);
    M2C_FIELD(arg1, u8 *, 0x100) = 0xFF;
    var_s1 = 0;
    if (M2C_FIELD(arg0, u8 *, 0x64) != 0) {
for (;;)
{
        temp = var_s1 & 0xFF;
        var_s0 = 1;
        temp_a3 = temp;
        if (temp_a3 == 0) {
            var_s0 = M2C_FIELD(arg0, s32 *, 0x60);
        }
        var_v0 = func_802DE974(arg0, (u16 *) &sp10[0], 0, temp_a3);
        var_a1 = var_s0;
        if ((var_v0 == 0) || (var_v0 == 3)) {
            if (var_a1 < 0x80) {
                temp_a3_2 = var_s1;
                var_a2 = &(&sp10[0])[var_a1];
                do {
                    temp_a3_2_copy = temp_a3_2;
                    temp_a0 = *(u16 *)var_a2;
                    temp_v1 = temp_a0 & 0xFFFF;
                    var_a1 += 1;
                    if (temp_v1 >= M2C_FIELD(arg0, s32 *, 0x60)) {
                        temp_v1_2 = (u32) temp_v1 >> 8;
                        if (temp_v1_2 != temp_a3_2_copy) {
                            temp_v0 = arg1 + (((u32) (temp_a0 & 0xFF) >> 2) + ((temp_v1_2 & 7) << 5));
                            M2C_FIELD(temp_v0, u8 *, 0x101) |= (1 << (temp_a3_2_copy & 7));
                        }
                    }
                    var_a2 += 2;
                } while (var_a1 < 0x80);
            }
            var_s1 += 1;
            if ((u32) (var_s1 & 0xFF) >= (u8) M2C_FIELD(arg0, u8 *, 0x64)) {
                goto block_15;
            }
            continue;
        }
break;
}
    } else {
block_15:
        var_v0 = 0;
    }
    return var_v0;
}
