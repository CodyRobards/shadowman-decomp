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

M2C_UNK func_8022E848(void *, void *, f32, M2C_UNK, s32, s32, s32, M2C_UNK *); /* extern */
M2C_UNK func_8025DAB8(s32 *, M2C_UNK *);            /* extern */
M2C_UNK func_8025DCDC(u8, s32, s32, s32);           /* extern */
M2C_UNK func_8025DD7C(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_80296738(s32);                             /* extern */
s32 func_802968C0(M2C_UNK, M2C_UNK);                /* extern */
extern s32 D_8002C1B0;
extern s32 D_8002C754;
extern M2C_UNK D_800619F0;

void func_802AE290(void *arg0) {
    M2C_UNK sp20;
    s32 sp38;
    s32 sp3C;
    s32 sp40;
    s32 sp44;
    s32 sp48;
    s32 sp4C;
    f32 sp50;
    M2C_UNK sp54;
    s32 sp84;
    s32 sp88;
    s32 sp8C;
    u8 sp90;
    s32 spA0;
    M2C_UNK var_a3;
    f32 temp_f0;
    f32 temp_f4;
    f32 temp_f4_2;
    f64 var_f4;
    s32 temp_a1;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 var_a1;
    s32 var_s2;
    s32 var_s3;
    u32 *temp_s1;
    u32 temp_v0_2;
    u32 var_s0;

    temp_s1 = M2C_FIELD(arg0, u32 **, 0xC);
    temp_v0 = func_80296738(0x26);
    D_8002C1B0 = temp_v0;
    if (temp_v0 != 0) {
        if (M2C_FIELD(arg0, s8 *, 0x51) != 2) {
            if (temp_s1 != NULL) {
                temp_v0_2 = *temp_s1;
                if (temp_v0_2 != 0) {
                    var_s0 = 0;
                    if ((temp_v0_2 - 1) != 0) {
                        var_s3 = 0x14;
                        var_s2 = 8;
                        __repair_rows: {
                            var_a3 = 0;
                            if (var_s0 != 0) {
                                var_a3 = 3;
                                if (var_s0 != (*temp_s1 - 2)) {
                                    var_a3 = 1;
                                }
                            }
                            temp_v1 = 0x20 - ((u32) (var_s0 << 5) / (u32) *temp_s1);
                            var_f4 = (f64) temp_v1;
                            if (temp_v1 < 0) {
                                var_f4 += *(f64 *)0x216700;
                            }
                            func_8022E848(temp_s1 + var_s2, temp_s1 + var_s3, (f32) var_f4, var_a3, 0xFF, 0x46, 0, &D_800619F0);
                            var_s3 += 0xC;
                            var_s0 += 1;
                            var_s2 += 0xC;
                        }
if (var_s0 < (u32) (*temp_s1 - 1)) goto __repair_rows;
                    }
                }
            }
        } else {
            temp_v0_3 = func_80296738(D_8002C754);
            spA0 = temp_v0_3;
            if (temp_v0_3 != 0) {
                sp44 = M2C_FIELD(arg0, s32 *, 0x54);
                sp48 = M2C_FIELD(arg0, s32 *, 0x58);
                sp4C = M2C_FIELD(arg0, s32 *, 0x5C);
                sp38 = M2C_FIELD(arg0, s32 *, 0x84);
                sp3C = M2C_FIELD(arg0, s32 *, 0x88);
                sp40 = M2C_FIELD(arg0, s32 *, 0x8C);
                sp84 = func_802968C0(0x11, 0);
                sp8C = 0;
                sp88 = 0;
                sp90 = 0xFF;
                temp_f4 = *(f32 *)0x216708;
                sp50 = temp_f4 - ((M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * temp_f4);
                func_8025DAB8(&sp38, &sp54);
                temp_f0 = (M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * *(f32 *)0x21670C;
                temp_f4_2 = *(f32 *)0x216710;
                if (temp_f4_2 <= temp_f0) {
                    var_a1 = (s32) (temp_f0 - temp_f4_2) | 0x80000000;
                } else {
                    var_a1 = (s32) temp_f0;
                }
                temp_a1 = var_a1 & 0xFF;
                func_8025DCDC(sp90, temp_a1, temp_a1, temp_a1);
                func_8025DD7C(&sp20, 6, 0x46, -1);
            }
        }
    }
}
