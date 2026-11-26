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

extern u16 D_8002C110;
extern u16 D_8002C112;
extern void *D_8002D210;
extern M2C_UNK D_800597B0;

void func_8022D91C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 unkspA;
    s32 unksp2;
    s32 unkspE;
    s32 unksp6;
    s32 sp0;                                        /* compiler-managed */
    s32 sp4;                                        /* compiler-managed */
    s32 sp8;
    s32 spC;
    s16 temp_a3_3;
    s16 temp_a3_4;
    s16 temp_t1;
    s16 temp_t1_2;
    s16 temp_t3;
    s16 var_t5;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_a3_2;
    s32 temp_t2;
    s32 temp_t4;
    s32 temp_t5;
    s32 temp_v0;
    s32 temp_v0_2;

    temp_a0 = -(arg0 + M2C_FIELD(&D_800597B0, s16 *, 0xA));
    temp_t5 = M2C_FIELD(D_8002D210, s32 *, 0x1C);
    temp_v0 = M2C_FIELD(D_8002D210, s32 *, 0x30);
    sp0 = temp_v0;
    sp8 = temp_v0;
    temp_a1 = -(arg1 + M2C_FIELD(&D_800597B0, s16 *, 0xC));
    temp_a3 = arg3 + M2C_FIELD(&D_800597B0, s16 *, 0x10);
    temp_t4 = (s32) -temp_a3 / 2;
    temp_t3 = ((u16) sp8 + temp_t4) - temp_a1;
    temp_a3_2 = temp_a3 * -2;
    temp_t1 = (unkspA - temp_a3_2) - temp_a1;
    temp_a2 = arg2 + M2C_FIELD(&D_800597B0, s16 *, 0xE);
    temp_v0_2 = M2C_FIELD(D_8002D210, s32 *, 0x44);
    var_t5 = ((((temp_t5 >> 0x10) + ((s32) -temp_a2 / 2)) - temp_a0) << 0x10) | (((temp_t5 - (temp_a2 * -2)) - temp_a0) & 0xFFFF);
    sp4 = temp_v0_2;
    spC = temp_v0_2;
    unksp2 = temp_t1;
    temp_t1_2 = temp_t1 - 3;
    sp0 = temp_t3;
    unksp2 = temp_t1_2;
    temp_a3_3 = (unkspE - temp_a3_2) - temp_a1;
    unksp6 = temp_a3_3;
    temp_a3_4 = temp_a3_3 - 3;
    sp4 = ((u16) spC + temp_t4) - temp_a1;
    temp_t2 = (M2C_FIELD(D_8002D210, s32 *, 0x2C) & 0xFFFF0000) | (((s32) ((D_8002C112 - 6) << 0xB) / (s32) (temp_t1 - temp_t3)) & 0xFFFF);
    temp_a0_2 = (s32) (D_8002C110 << 0xA) / (s32) (var_t5 - (var_t5 >> 0x10));
    unksp6 = temp_a3_4;
    if ((unkspA << 0x10) < (temp_t1_2 << 0x10)) {
        unksp2 = unkspA;
    }
    if ((unkspE << 0x10) < (temp_a3_4 << 0x10)) {
        unksp6 = unkspE;
    }
    if ((s16) temp_t5 < var_t5) {
        var_t5 = (var_t5 & 0xFFFF0000) | (temp_t5 & 0xFFFF);
    }
    M2C_FIELD(D_8002D210, s32 *, 0x2C) = temp_t2;
    M2C_FIELD(D_8002D210, s32 *, 0x40) = temp_t2;
    M2C_FIELD(D_8002D210, s32 *, 0x30) = (s32) sp0;
    M2C_FIELD(D_8002D210, s32 *, 0x28) = 0;
    M2C_FIELD(D_8002D210, s32 *, 0x3C) = (s32) (D_8002C110 * 2);
    M2C_FIELD(D_8002D210, s32 *, 8) = (s32) D_8002C110;
    M2C_FIELD(D_8002D210, s32 *, 0x20) = temp_a0_2;
    M2C_FIELD(D_8002D210, s32 *, 0x1C) = (s32) var_t5;
    M2C_FIELD(D_8002D210, s32 *, 0x44) = (s32) sp4;
}
