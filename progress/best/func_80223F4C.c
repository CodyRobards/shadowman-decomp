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

s32 func_8011365C();
s32 func_8021D4C0();
void *func_8021E344();
s32 func_8021E37C();
s32 func_8021E3BC();
s32 func_802228F0();
s32 func_802234F4();
s32 func_802245B8();
s32 func_80224820();
s32 func_802250C4();
s32 func_80225910();
s32 func_802259B0();
s32 func_80225A50();
s32 func_802387D8();
extern s32 D_8002C0F0;
extern void *D_8005387C;
extern void *D_80056998;
extern void *D_800569A4;
extern s32 D_8005EA2C;

void func_80223F4C(void *arg0, s32 arg1) {
    s32 sp20;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_s0;
    s32 var_s2;
    s32 var_s3;
    u16 temp_v0_4;
    u16 temp_v0_6;
    u16 temp_v0_8;
    void *temp_s1;
    void *temp_t0;
    void *temp_t0_2;
    void *temp_v0_5;
    void *temp_v0_7;
    void *temp_v0_9;

    temp_s1 = M2C_FIELD(arg0, s32 **, 0x64);
    var_s0 = arg1;
    if (D_8002C0F0 & 4) {
        if (M2C_FIELD(temp_s1, s32 *, 0x3C) & 0x7F) {
            func_802245B8(arg0, temp_s1);
            return;
        }
        if (var_s0 & 0xFF) {
            temp_v0 = func_80224820(temp_s1, 0, M2C_FIELD(temp_s1, u16 *, 0x32));
            if (temp_v0 != 0) {
                if (temp_v0 == 1) {
                    var_s0 = 0;
                }
                goto block_7;
            }
        } else {
block_7:
            var_s3 = M2C_FIELD(temp_s1, s32 *, 0x14);
            temp_v0_2 = func_802250C4(arg0, temp_s1, var_s3, M2C_FIELD(temp_s1, u16 *, 0x30), (s32) (s16) M2C_FIELD(temp_s1, s32 *, 0x3C), var_s0 & 0xFF);
            if ((temp_v0_2 != 0) && (var_s2 = func_8021E37C(temp_v0_2), (var_s2 != 0))) {
                if ((u16) M2C_FIELD(temp_s1, s32 *, 0x3C) & 8) {
                    func_802387D8(arg0);
                }
                if (func_802228F0(D_8005EA2C + 0x3C, &sp20) != 0) {
                    temp_v0_3 = func_8021D4C0();
                    if (temp_v0_3 == 0) {
                        func_8021E3BC(var_s2);
                        return;
                    }
                    func_8011365C(&sp20, temp_v0_3);
                    temp_v0_4 = M2C_FIELD(temp_s1, u16 *, 0x40);
                    if (temp_v0_4 != 0) {
                        temp_v0_5 = func_8021E344(temp_v0_4);
                        if (temp_v0_5 != NULL) {
                            func_80225910(0x3F);
                            M2C_FIELD(D_8005387C, s32 *, 0) = 0xDE000000;
                            M2C_FIELD(D_8005387C, s32 **, 4) = temp_v0_5;
                            M2C_FIELD(temp_v0_5, s32 *, 0) = 0xDA380000;
                            M2C_FIELD(temp_v0_5, s32 *, 4) = temp_v0_3;
                            D_8005387C += 8;
                            var_s2 = func_802234F4(temp_v0_5 + 8, var_s2, temp_s1, var_s3, (s32) M2C_FIELD(temp_s1, u16 *, 0x46), 0, 1);
                            var_s3 += M2C_FIELD(temp_s1, u16 *, 0x46) * 0x12;
                            goto block_17;
                        }
                    } else {
block_17:
                        temp_v0_6 = M2C_FIELD(temp_s1, u16 *, 0x42);
                        if (temp_v0_6 != 0) {
                            temp_v0_7 = func_8021E344(temp_v0_6);
                            if (temp_v0_7 != NULL) {
                                func_802259B0(0x3F);
                                temp_t0 = D_80056998;
                                D_80056998 += 8;
                                M2C_FIELD(temp_t0, s32 *, 0) = 0xDE000000;
                                M2C_FIELD(temp_t0, s32 **, 4) = temp_v0_7;
                                M2C_FIELD(temp_v0_7, s32 *, 0) = 0xDA380000;
                                M2C_FIELD(temp_v0_7, s32 *, 4) = temp_v0_3;
                                var_s2 = func_802234F4(temp_v0_7 + 8, var_s2, temp_s1, var_s3, (s32) M2C_FIELD(temp_s1, u16 *, 0x48), 1, 1);
                                var_s3 += M2C_FIELD(temp_s1, u16 *, 0x48) * 0x12;
                                goto block_20;
                            }
                        } else {
block_20:
                            temp_v0_8 = M2C_FIELD(temp_s1, u16 *, 0x44);
                            if (temp_v0_8 != 0) {
                                temp_v0_9 = func_8021E344(temp_v0_8);
                                if (temp_v0_9 != NULL) {
                                    func_80225A50(0x3F);
                                    temp_t0_2 = D_800569A4;
                                    D_800569A4 += 8;
                                    M2C_FIELD(temp_t0_2, s32 *, 0) = 0xDE000000;
                                    M2C_FIELD(temp_t0_2, s32 **, 4) = temp_v0_9;
                                    M2C_FIELD(temp_v0_9, s32 *, 0) = 0xDA380000;
                                    M2C_FIELD(temp_v0_9, s32 *, 4) = temp_v0_3;
                                    func_802234F4(temp_v0_9 + 8, var_s2, temp_s1, var_s3, (s32) M2C_FIELD(temp_s1, u16 *, 0x4A), 2, 1);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
