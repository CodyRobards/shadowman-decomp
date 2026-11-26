/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

s8 func_80108908(s16, s32, s32, s16, f32, s32); /* extern */
s32 func_80108A18(u8, s16, s32, s32, s32, f32); /* extern */
f32 func_80108D1C();
s32 func_80108DA8();
s32 func_80109A78();
s32 func_802393D4();
extern char D_8001E5B0[];
extern s32 D_8002E0A0;
extern s32 D_80030C58;
extern s32 D_800458F0;
extern s32 D_80074BF4;

void func_801096B0(void *arg0) {
    s32 sp18;
    s32 temp_a0;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 var_a1;
    s32 var_s1;
    s32 var_v0;
    s8 temp_v0_2;
    void *temp_s0;

    temp_s0 = arg0 + 8;
    if (D_80074BF4 & 1) {
        func_80108DA8(&sp18, M2C_FIELD(arg0, s32 *, 8));
        var_s1 = (s32) func_80108D1C(&sp18, *((M2C_FIELD(temp_s0, u16 *, 6) * 0xC) + D_8001E5B0));
        if (D_800458F0 != 0) {
            var_s1 = var_s1 >> 2;
        }
        temp_v0 = var_s1 < 0xFA1;
        if (M2C_FIELD(temp_s0, s32 *, 4) & 0x800000) {
            if (temp_v0 == 0) {
                var_v0 = M2C_FIELD(temp_s0, s16 *, 0xC) - var_s1;
                if (var_v0 < 0) {
                    var_v0 = -var_v0;
                }
                if (var_v0 >= 0x1F5) {
                    func_80108A18((u8) M2C_FIELD(temp_s0, s32 *, 4), (s16) M2C_FIELD(temp_s0, u16 *, 6), 0, 0x3F, (s32) (s16) var_s1, *(f32 *)0x100698);
                    M2C_FIELD(temp_s0, s16 *, 0xC) = (s16) var_s1;
                }
            } else {
                func_80109A78((s8) M2C_FIELD(temp_s0, s32 *, 4));
                temp_a0 = M2C_FIELD(temp_s0, s32 *, 4) & 0xFF7FFFFF;
                M2C_FIELD(temp_s0, s32 *, 4) = temp_a0;
                if ((temp_a0 & 0x7F0000) != 0x7F0000) {
                    var_a1 = *(s32 *)((((s32) (temp_a0 << 9) >> 0x19) * 4) + D_80030C58);
                    goto block_15;
                }
            }
        } else if (temp_v0 == 0) {
            temp_v0_2 = func_80108908((s16) M2C_FIELD(temp_s0, u16 *, 6), 0, 0x3F, (s16) var_s1, *(f32 *)0x10069C, 1);
            M2C_FIELD(temp_s0, s32 *, 4) = temp_v0_2;
            if (temp_v0_2 != -1) {
                M2C_FIELD(temp_s0, s16 *, 0xC) = (s16) var_s1;
                temp_v0_3 = M2C_FIELD(temp_s0, s32 *, 4) | 0x800000;
                M2C_FIELD(temp_s0, s32 *, 4) = temp_v0_3;
                if ((temp_v0_3 & 0x7F0000) != 0x7F0000) {
                    var_a1 = D_8002E0A0;
block_15:
                    func_802393D4(arg0, var_a1);
                }
            }
        }
    }
}
