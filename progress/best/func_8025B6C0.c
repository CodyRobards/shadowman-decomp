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

u16 func_80231A5C(void *);                          /* extern */
s32 func_80232BD8(void *, f32, M2C_UNK);            /* extern */
M2C_UNK func_80239C38(void *, void *);              /* extern */
M2C_UNK func_8023AF20(void *);                      /* extern */
M2C_UNK func_8023AFD0(void *);                      /* extern */
M2C_UNK func_8025B40C(void *);                      /* extern */
s32 func_802D0B28(s32, s8, M2C_UNK);                /* extern */
extern s32 D_8002D2B4;
extern s32 D_8005EA14;
extern s32 D_80074BF4;
extern u8 D_8007DB98;

void func_8025B6C0(void *arg0) {
    M2C_UNK (*temp_v0)(void *);
    M2C_UNK (*temp_v0_2)(void *);
    M2C_UNK (*temp_v1_2)(void *);
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f9;
    s16 temp_s3;
    s32 *var_v0;
    u16 temp_v0_5;
    u16 temp_v1;
    u16 temp_v1_3;
    u32 var_v0_2;
    void *temp_a0;
    void *temp_s0;
    void *temp_s1;
    void *temp_v0_3;
    void *temp_v0_4;

    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s3 = M2C_FIELD(arg0, s16 *, 0x14);
    var_v0 = &D_80074BF4;
    if (D_80074BF4 & 1) {
        temp_v1 = M2C_FIELD(arg0, u16 *, 0x16);
        if (!(temp_v1 & 4)) {
            temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 0xC);
            func_8023AFD0(temp_s0);
            if (func_802D0B28(D_8005EA14, M2C_FIELD(temp_s0, s8 *, 0x71), 0) != 0) {
                temp_v0 = M2C_FIELD(temp_s1, M2C_UNK (**)(void *), 0x1C);
                if (temp_v0 != NULL) {
                    temp_v0(arg0);
                    var_v0 = (s32 *)0x80070000;
                } else {
                    goto block_9;
                }
            } else {
                temp_v1_2 = M2C_FIELD(temp_s1, M2C_UNK (**)(void *), 0x1C);
                var_v0 = &D_80074BF4;
                if (temp_v1_2 != NULL) {
                    var_v0 = &D_80074BF4;
                    if (M2C_FIELD(temp_s1, u16 *, 0x18) & 0x4000) {
                        temp_v1_2(arg0);
                        var_v0 = (s32 *)0x80070000;
                    }
                }
            }
        } else {
            M2C_FIELD(arg0, u16 *, 0x16) = (u16) (temp_v1 & 0xFFFB);
block_9:
            var_v0 = &D_80074BF4;
        }
    }
    if ((*var_v0 & 2) && (temp_v1_3 = M2C_FIELD(temp_s0, u16 *, 0x7E), ((temp_v1_3 & 0x1000) == 0)) && (D_8007DB98 == 0)) {
        if (!(temp_v1_3 & 0x20)) {
            if (M2C_FIELD(temp_s0, s8 *, 0x71) != D_8002D2B4) {
                return;
            }
            goto block_21;
        }
        if ((M2C_FIELD(temp_s0, s8 *, 0x71) == D_8002D2B4) || (M2C_FIELD(temp_s0, s8 *, 0x74) == D_8002D2B4) || (M2C_FIELD(temp_s0, s8 *, 0x75) == D_8002D2B4) || (M2C_FIELD(temp_s0, s8 *, 0x76) == D_8002D2B4) || (M2C_FIELD(temp_s0, s8 *, 0x77) == D_8002D2B4)) {
block_21:
            if (M2C_FIELD(temp_s0, u16 *, 0x7E) & 0x2000) {
                temp_v0_2 = M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0xC), M2C_UNK (**)(void *), 0x1C);
                if (temp_v0_2 != NULL) {
                    temp_v0_2(arg0);
                }
            }
            if (!(M2C_FIELD(temp_s0, u16 *, 0x7E) & 0x800)) {
                func_80239C38(temp_s0 + 0x18, temp_s0 + 0x34);
            }
            M2C_FIELD(temp_s0, f32 *, 0x58) = (f32) M2C_FIELD(temp_s0, f32 *, 0x24);
            M2C_FIELD(temp_s0, f32 *, 0x5C) = (f32) M2C_FIELD(temp_s0, f32 *, 0x28);
            M2C_FIELD(temp_s0, f32 *, 0x60) = (f32) M2C_FIELD(temp_s0, f32 *, 0x2C);
            if (!(M2C_FIELD(temp_s0, u16 *, 0x7E) & 0x800)) {
                temp_f9 = M2C_FIELD(temp_s0, f32 *, 0x30);
                if (temp_f9 != *(f32 *)0x20986C) {
                    M2C_FIELD(temp_s0, f32 *, 0x34) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x34) * temp_f9);
                    M2C_FIELD(temp_s0, f32 *, 0x44) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x44) * temp_f9);
                    M2C_FIELD(temp_s0, f32 *, 0x54) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x54) * temp_f9);
                }
            }
            temp_v0_3 = M2C_FIELD(temp_s0, M2C_UNK **, 0x64);
            temp_a0 = temp_v0_3 + 0xC;
            temp_f3 = (f32) M2C_FIELD(temp_v0_3, s16 *, 0xC);
            temp_v0_4 = temp_s0 + 0x34;
            temp_f5 = (f32) M2C_FIELD(temp_a0, s16 *, 2);
            temp_f4 = (f32) M2C_FIELD(temp_a0, s16 *, 4);
            M2C_FIELD(temp_s0, f32 *, 0) = (f32) ((temp_f3 * M2C_FIELD(temp_s0, f32 *, 0x34)) + (temp_f5 * M2C_FIELD(temp_v0_4, f32 *, 4)) + (temp_f4 * M2C_FIELD(temp_v0_4, f32 *, 8)) + M2C_FIELD(temp_v0_4, f32 *, 0x24));
            M2C_FIELD(temp_s0, f32 *, 4) = (f32) ((temp_f3 * M2C_FIELD(temp_v0_4, f32 *, 0xC)) + (temp_f5 * M2C_FIELD(temp_v0_4, f32 *, 0x10)) + (temp_f4 * M2C_FIELD(temp_v0_4, f32 *, 0x14)) + M2C_FIELD(temp_v0_4, f32 *, 0x28));
            M2C_FIELD(temp_s0, f32 *, 8) = (f32) ((temp_f3 * M2C_FIELD(temp_v0_4, f32 *, 0x18)) + (temp_f5 * M2C_FIELD(temp_v0_4, f32 *, 0x1C)) + (temp_f4 * M2C_FIELD(temp_v0_4, f32 *, 0x20)) + M2C_FIELD(temp_v0_4, f32 *, 0x2C));
            if (!(M2C_FIELD(temp_s0, u16 *, 0x7E) & 0x400) || !(M2C_FIELD(temp_s0, u16 *, 0x78) & 1)) {
                temp_v0_5 = func_80231A5C(temp_s0);
                M2C_FIELD(temp_s0, u16 *, 0x78) = temp_v0_5;
                if (!(temp_v0_5 & 1) && ((var_v0_2 = temp_s3 - 0xB0, (((s16) M2C_FIELD(temp_s0, u16 *, 0x7E) & 0x8000) != 0)) || (var_v0_2 = temp_s3 - 0xB0, (func_80232BD8(temp_s0, (f32) M2C_FIELD(M2C_FIELD(temp_s0, M2C_UNK **, 0x64), u16 *, 0x12), 5) != 0)))) {
                    if (var_v0_2 < 0xBU) {
                        func_8025B40C(arg0);
                    }
                    func_8023AF20(temp_s0);
                }
            }
        }
    }
}
