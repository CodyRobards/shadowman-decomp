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

u8 *func_80103878(u8, M2C_UNK, M2C_UNK);            /* extern */
u8 *func_801043F8(u8, M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_80104458(s32, s16);                    /* extern */
s32 func_80104C50(s32, s16);                        /* extern */
M2C_UNK func_80104DE0(s32);                         /* extern */
s32 func_80104EB0(s32);                             /* extern */
M2C_UNK func_80104EC4(u8 *, M2C_UNK, u8, s32);      /* extern */
M2C_UNK func_80231380(u8 *, u8 *);                  /* extern */
M2C_UNK func_80232DD0(u8 *, u16);                   /* extern */
M2C_UNK func_80232E84(u8 *, u16);                   /* extern */
M2C_UNK func_8023301C(u8 *, u16);                   /* extern */
M2C_UNK func_80233094(u8 *, u16);                   /* extern */
M2C_UNK func_802330F0(u8 *, u16);                   /* extern */
M2C_UNK func_8023317C(u8 *, u16);                   /* extern */
s8 func_8023646C(s32);                              /* extern */
s16 func_8023648C();               /* extern */
s32 func_802364D0(s32);                             /* extern */
M2C_UNK func_8023A208(void *, s32);                 /* extern */
extern s32 D_8002D400;
extern s32 D_8002D404;
extern s32 D_8005E9FC;
extern s32 D_800619D0;
extern u8 D_8007DB7D;

void func_8023A8A0(void *arg0, u8 arg1) {
    s32 unksp16;
    s32 unksp1A;
    s32 unksp1E;
    u8 sp10;
    s32 sp14;
    s32 sp18;
    s32 sp1C;
    s32 sp20;
    s32 sp24;
    s32 sp28;
    s16 temp_a1;
    s16 temp_fp;
    s16 temp_s2;
    s16 temp_s6;
    s16 temp_v0_3;
    s16 temp_v0_6;
    s16 temp_v0_8;
    s16 var_s0;
    s32 temp_s3;
    s32 temp_s5;
    s32 temp_s5_2;
    s32 temp_s7;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_v0;
    u16 temp_v0_4;
    u16 temp_v0_5;
    u32 var_s1;
    u32 var_s1_2;
    u8 *temp_v0_10;
    u8 *temp_v0_7;
    u8 *temp_v0_9;
    u8 *temp_v1;
    u8 *var_s3;
    u8 *var_v1;
    u8 temp_s1;

    sp28 = 0;
    sp10 = arg1;
    temp_a1 = M2C_FIELD(arg0, s16 *, 0x14);
    var_s0 = 0;
    if (temp_a1 == -1) {
        M2C_FIELD(arg0, u8 **, 8) = NULL;
        return;
    }
    func_80104458(M2C_FIELD(arg0, s32 *, 0x10), temp_a1);
    temp_v0 = func_80104C50(M2C_FIELD(arg0, s32 *, 0x10), M2C_FIELD(arg0, s16 *, 0x14));
    temp_v0_2 = func_802364D0(temp_v0);
    if (temp_v0_2 == 0x454D7063) {
        func_8023A208(arg0, temp_v0);
        return;
    }
    if ((temp_v0_2 <= 0x454D7063) && (temp_v0_2 == 0x454D616E)) {
        sp28 = 1;
    }
    if ((sp28 == 0) || (sp28 == 1)) {
        func_802364D0(temp_v0);
    }
    temp_fp = func_8023648C(temp_v0);
    temp_s2 = func_8023648C(temp_v0);
    temp_s6 = func_8023648C(temp_v0);
    sp1C = (s32) func_8023648C(temp_v0);
    sp18 = (s32) func_8023648C(temp_v0);
    sp14 = (s32) func_8023648C(temp_v0);
    if ((D_800619D0 < temp_s2) && (D_8007DB7D == 0)) {
        D_800619D0 = (s32) temp_s2;
    }
    if (sp28 != 0) {
        if (sp28 != 1) {
            var_v0 = temp_fp * 9;
        } else {
            var_s0 = 0;
            goto block_18;
        }
    } else {
        var_s0 = temp_s2;
block_18:
        var_v0 = temp_fp * 9;
    }
    sp20 = (((var_v0 * 2) + 3) & ~3) + 0x54;
    sp24 = sp20 + (((var_s0 * 6) + 3) & ~3);
    temp_s7 = sp24 + (((temp_s6 * 6) + 3) & ~3);
    temp_s5 = temp_s7 + (((sp14 * 4) + 3) & ~3);
    temp_s3 = temp_s5 + (((sp18 * 8) + 3) & ~3);
    temp_s1 = temp_s3 + (((sp1C * 0x10) + 3) & ~3);
    if (sp10 != 0) {
        var_v1 = func_80103878(temp_s1, 2, 0);
    } else {
        var_v1 = func_801043F8(temp_s1, 2, 0);
    }
    M2C_FIELD(var_v1, u8 **, 0x14) = (u8 *) (var_v1 + 0x54);
    M2C_FIELD(var_v1, u8 **, 0x18) = &var_v1[sp20];
    M2C_FIELD(var_v1, u8 **, 0x20) = &var_v1[sp24];
    M2C_FIELD(var_v1, u8 **, 0x24) = &var_v1[temp_s7];
    M2C_FIELD(var_v1, u8 **, 0x28) = &var_v1[temp_s5];
    M2C_FIELD(var_v1, u8 **, 0x1C) = &var_v1[temp_s3];
    M2C_FIELD(var_v1, s16 *, 0x30) = temp_fp;
    M2C_FIELD(var_v1, s16 *, 0x32) = temp_s2;
    M2C_FIELD(var_v1, s16 *, 0x36) = temp_s6;
    M2C_FIELD(var_v1, u16 *, 0x38) = unksp16;
    M2C_FIELD(var_v1, u16 *, 0x3A) = unksp1A;
    M2C_FIELD(var_v1, s16 *, 0x3C) = 0xF;
    D_8002D404 += temp_s1;
    M2C_FIELD(var_v1, u16 *, 0x34) = unksp1E;
    D_8002D400 += 1;
    M2C_FIELD(var_v1, s16 *, 0x46) = func_8023648C(temp_v0, &D_8002D400, &D_8002D404);
    M2C_FIELD(var_v1, s16 *, 0x48) = func_8023648C(temp_v0);
    M2C_FIELD(var_v1, s16 *, 0x4A) = func_8023648C(temp_v0);
    M2C_FIELD(var_v1, s16 *, 0x40) = func_8023648C(temp_v0);
    M2C_FIELD(var_v1, s16 *, 0x42) = func_8023648C(temp_v0);
    temp_v0_3 = func_8023648C(temp_v0);
    M2C_FIELD(var_v1, s16 *, 0x44) = temp_v0_3;
    if (temp_v0_3 & 0xFFFF) {
        M2C_FIELD(var_v1, s16 *, 0x44) = (s16) (temp_v0_3 + 2);
    }
    temp_v0_4 = (u16) M2C_FIELD(var_v1, s16 *, 0x40);
    if (temp_v0_4 != 0) {
        M2C_FIELD(var_v1, s16 *, 0x40) = (s16) (temp_v0_4 + 2);
    }
    temp_v0_5 = (u16) M2C_FIELD(var_v1, s16 *, 0x42);
    if (temp_v0_5 != 0) {
        M2C_FIELD(var_v1, s16 *, 0x42) = (s16) (temp_v0_5 + 2);
    }
    temp_s5_2 = D_8005E9FC;
    D_8005E9FC = temp_v0;
    func_80232E84(M2C_FIELD(var_v1, u8 **, 0x14), (u16) M2C_FIELD(var_v1, s16 *, 0x30));
    func_8023301C(M2C_FIELD(var_v1, u8 **, 0x20), (u16) M2C_FIELD(var_v1, s16 *, 0x36));
    func_8023317C(M2C_FIELD(var_v1, u8 **, 0x1C), M2C_FIELD(var_v1, u16 *, 0x34));
    func_802330F0(M2C_FIELD(var_v1, u8 **, 0x28), M2C_FIELD(var_v1, u16 *, 0x3A));
    func_80233094(M2C_FIELD(var_v1, u8 **, 0x24), M2C_FIELD(var_v1, u16 *, 0x38));
    if (sp28 == 0) {
        M2C_FIELD(var_v1, u8 **, 0x2C) = NULL;
        func_80232DD0(M2C_FIELD(var_v1, u8 **, 0x18), (u16) M2C_FIELD(var_v1, s16 *, 0x32));
    } else {
        func_802364D0(temp_v0);
        if (sp10 != 0) {
            temp_v0_6 = func_8023648C(temp_v0);
            temp_v0_7 = func_80103878(temp_v0_6 * 0xC, 2, 0);
            M2C_FIELD(var_v1, u8 **, 0x2C) = temp_v0_7;
            *temp_v0_7 = (u8) temp_v0_6;
            M2C_FIELD(M2C_FIELD(var_v1, u8 **, 0x2C), u8 *, 1) = func_8023648C(temp_v0);
            M2C_FIELD(M2C_FIELD(var_v1, u8 **, 0x2C), u8 **, 4) = func_80103878(M2C_FIELD(M2C_FIELD(var_v1, u8 **, 0x2C), u8 *, 1), 2, 0);
            var_s3 = func_80103878((u16) M2C_FIELD(var_v1, s16 *, 0x32) * (M2C_FIELD(M2C_FIELD(var_v1, u8 **, 0x2C), u8 *, 0) * 6), 2, 0);
        } else {
            temp_v0_8 = func_8023648C(temp_v0);
            temp_v0_9 = func_801043F8(temp_v0_8 * 0xC, 2, 0);
            M2C_FIELD(var_v1, u8 **, 0x2C) = temp_v0_9;
            *temp_v0_9 = (u8) temp_v0_8;
            M2C_FIELD(M2C_FIELD(var_v1, u8 **, 0x2C), u8 *, 1) = func_8023648C(temp_v0);
            M2C_FIELD(M2C_FIELD(var_v1, u8 **, 0x2C), u8 **, 4) = func_801043F8(M2C_FIELD(M2C_FIELD(var_v1, u8 **, 0x2C), u8 *, 1), 2, 0);
            var_s3 = func_801043F8((u16) M2C_FIELD(var_v1, s16 *, 0x32) * (M2C_FIELD(M2C_FIELD(var_v1, u8 **, 0x2C), u8 *, 0) * 6), 2, 0);
        }
        temp_v0_10 = M2C_FIELD(var_v1, u8 **, 0x2C);
        func_80104EC4(M2C_FIELD(temp_v0_10, u8 **, 4), 1, M2C_FIELD(temp_v0_10, u8 *, 1), temp_v0);
        var_s1 = 0;
        if (M2C_FIELD(M2C_FIELD(var_v1, u8 **, 0x2C), u8 *, 0) != 0) {
            var_s2 = 0;
            do {
                M2C_FIELD(&M2C_FIELD(var_v1, u8 **, 0x2C)[var_s2], s8 *, 2) = func_8023646C(temp_v0);
                var_s1 += 1;
                var_s2 += 0xC;
            } while (var_s1 < (u8) M2C_FIELD(M2C_FIELD(var_v1, u8 **, 0x2C), u8 *, 0));
        }
        var_s1_2 = 0;
        if (M2C_FIELD(M2C_FIELD(var_v1, u8 **, 0x2C), u8 *, 0) != 0) {
            var_s2_2 = 0;
            do {
                *(s32 *)(var_s2_2 + M2C_FIELD(var_v1, u8 **, 0x2C)) = M2C_FIELD(M2C_FIELD(var_v1, u8 **, 0x2C), u8 *, 0);
                temp_v1 = &M2C_FIELD(var_v1, u8 **, 0x2C)[var_s2_2];
                if (M2C_FIELD(temp_v1, u8 *, 2) & 1) {
                    M2C_FIELD(temp_v1, u8 **, 8) = var_s3;
                    func_80232DD0(M2C_FIELD(&M2C_FIELD(var_v1, u8 **, 0x2C)[var_s2_2], u8 **, 8), (u16) M2C_FIELD(var_v1, s16 *, 0x32));
                    var_s3 += (u16) M2C_FIELD(var_v1, s16 *, 0x32) * 6;
                }
                var_s1_2 += 1;
                var_s2_2 += 0xC;
            } while (var_s1_2 < (u8) M2C_FIELD(M2C_FIELD(var_v1, u8 **, 0x2C), u8 *, 0));
        }
        M2C_FIELD(var_v1, u8 **, 0x18) = (u8 *) M2C_FIELD(M2C_FIELD(var_v1, u8 **, 0x2C), u8 **, 8);
    }
    if ((func_80104EB0(temp_v0) == 0) && (func_802364D0(temp_v0) == 0x41544558)) {
        M2C_FIELD(var_v1, s16 *, 0x50) = func_8023648C(temp_v0);
        M2C_FIELD(var_v1, s16 *, 0x52) = func_8023648C(temp_v0);
    }
    D_8005E9FC = temp_s5_2;
    func_80104DE0(temp_v0);
    func_80231380(var_v1, var_v1 + 0xC);
    M2C_FIELD(arg0, u8 **, 8) = var_v1;
}
