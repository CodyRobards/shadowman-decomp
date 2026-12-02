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
/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 func_8023DF7C();
s32 func_802C4308();
s32 func_802C7FF4();
s32 func_802C81E4();
s32 func_802C831C();
s32 func_802C8724();
s32 func_802C87E0();
s32 func_802C87EC();
f32 func_802C9F60();
f32 func_802CA1E4();
extern s32 D_209890;
extern s32 D_8002D420;
extern s32 D_8002D424;
extern s32 D_8002DBD0;
extern s32 D_800458AC;
extern s32 D_80074BB0;
extern s32 D_80075518;
extern s32 D_80075568;
extern u8 D_8007558C[];

struct __rows___base_D_209890_34 { struct { char p0[0x8]; s16 m8; char pa[0x2a]; } e[1]; };
void func_802C8128(void) {
    s32 *__base_D_209890;
    s32 *__base_D_8002DBD0;
    s32 *__base_D_8002D420;
    s32 *temp_a0;
    s32 var_s1;
    s32 var_s2;
    s32 temp;

    var_s2 = (s32) func_802C9F60(D_8007558C);
    var_s1 = (s32) func_802CA1E4(D_8007558C);
    __base_D_8002DBD0 = &D_8002DBD0;
    if ((*(s32 *)((s8 *)__base_D_8002DBD0 + 8)) != 0) {
        var_s2 = 0;
    }
    if ((*(s32 *)((s8 *)__base_D_8002DBD0 + 0x18)) != 0) {
        var_s1 = 0;
    }
    do { __base_D_8002D420 = &D_8002D420; } while (0);
    temp = (*__base_D_8002D420) & 0x80;
    if (temp) {
        if (D_800458AC == 0) {
            if ((*(s16 *)((s8 *)D_80075518 + 4)) == 0x43) {
                D_800458AC = 1;
                func_802C81E4(D_8007558C - 0x24, &D_80075518);
                return;
            }
            temp_a0 = D_8007558C - 0x24;
            if ((*(s16 *)((s8 *)D_80075518 + 4)) == 0x42) {
                func_802C81E4((D_8007558C - 0x24), &D_80075518);
                return;
            }
            func_8023DF7C((D_8007558C - 0x24), &D_80075518, 0x5B, 0xA, 0, 2);
            goto block_13;
        }
        goto block_14;
    }
block_13:
block_14:
    if ((u32) ((u16) (*(s16 *)((s8 *)D_80075518 + 4)) - 0x42) < 2U) {
        if ((var_s1 != 0) && (var_s2 != 0)) {
            func_8023DF7C(&D_80075568, &D_80075518, 0x41, 0xA, 0x28, 2);
        }
        if (((*(s16 *)((s8 *)D_80075518 + 4)) == 0x43) && (var_s1 != 0) && (var_s2 == 0)) {
            func_8023DF7C(&D_80075568, &D_80075518, 0x42, 0xA, 0x14, 2);
        }
        if (((*(s16 *)((s8 *)D_80075518 + 4)) == 0x42) && (var_s2 != 0) && (var_s1 == 0)) {
            func_8023DF7C(&D_80075568, &D_80075518, 0x43, 0xA, 0x14, 2);
        }
    }
    if ((*(s16 *)((s8 *)D_80075518 + 4)) == 0x41) {
        if (var_s1 == 0) {
            func_802C831C(&D_80075568, &D_80075518);
            return;
        }
        if (var_s2 == 0) {
            func_8023DF7C(&D_80075568, &D_80075518, 0x42, 0xA, 0x28, 2);
        }
        goto block_32;
    }
block_32:
    if (((*(s16 *)((s8 *)D_80075518 + 4)) == 0x43) && ((*(s16 *)((s8 *)D_80075518 + 2)) != -1)) {
        if ((*(u16 *)((s8 *)(((*(s16 *)((s8 *)D_80075518 + 2)) * 0x38) + (*(s32 *)((s8 *)D_80075518 + 0x30))) + 4)) & 2) {
            func_8023DF7C(&D_80075568, &D_80075518, 0xBC, 0xA, 0, 2);
        }
    }
    if (((*(s16 *)((s8 *)D_80075518 + 4)) == 0x42) && ((*(s16 *)((s8 *)D_80075518 + 0)) != -1) && ((*(u16 *)((s8 *)(((*(s16 *)((s8 *)D_80075518 + 0)) * 0x38) + (*(s32 *)((s8 *)D_80075518 + 0x30))) + 4)) & 2)) {
        func_8023DF7C(&D_80075568, &D_80075518, 0xBE, 0xA, 0, 2);
    }
    if (((*(s16 *)((s8 *)D_80075518 + 4)) == 0xBE) && (((*(s16 *)((s8 *)D_80075518 + 0)) == -1) || !((*(u16 *)((s8 *)(((*(s16 *)((s8 *)D_80075518 + 0)) * 0x38) + (*(s32 *)((s8 *)D_80075518 + 0x30))) + 4)) & 2))) {
        func_8023DF7C(&D_80075568, &D_80075518, 0xBF, 0xA, 0, 2);
    }
    if (((*(s16 *)((s8 *)D_80075518 + 4)) == 0xBC) && (((*(s16 *)((s8 *)D_80075518 + 2)) == -1) || !((*(u16 *)((s8 *)(((*(s16 *)((s8 *)D_80075518 + 2)) * 0x38) + (*(s32 *)((s8 *)D_80075518 + 0x30))) + 4)) & 2))) {
        func_8023DF7C(&D_80075568, &D_80075518, 0xBD, 0xA, 0, 2);
    }
    if (((*(s16 *)((s8 *)D_80075518 + 4)) == 0x1B) && ((*(&D_8002D420)) & 1) && ((*(s16 *)((s8 *)D_80075518 + 0x16)) >= 0xAB)) {
        if (func_802C7FF4() != 0) {
            s32 *__base_D_209890_a1;
            __base_D_209890_a1 = &D_209890;
            if ((((struct __rows___base_D_209890_34 *)__base_D_209890_a1)->e[D_80074BB0].m8) == 0) {
                func_802C87EC(&D_80075568, &D_80075518, 0x20, 0x6E, 0x28);
                return;
            }
            func_802C87EC(&D_80075568, &D_80075518, 0x1F, 0x6E, 0x28);
            return;
        }
        goto block_59;
    }
block_59:
    if (((*(s16 *)((s8 *)D_80075518 + 4)) == 0x4B) && ((*__base_D_8002D420) & 1) && ((*(s16 *)((s8 *)D_80075518 + 0x16)) >= 0xAB)) {
        if (func_802C7FF4() != 0) {
            func_802C87EC(&D_80075568, &D_80075518, 0x47, 0x82, 0x28);
            return;
        }
        goto block_66;
    }
block_66:
    if (((*(s16 *)((s8 *)D_80075518 + 4)) == 0x4C) && ((*__base_D_8002D420) & 1) && ((*(s16 *)((s8 *)D_80075518 + 0x16)) >= 0x5B)) {
        if (func_802C7FF4() != 0) {
            func_802C87EC(&D_80075568, &D_80075518, 0x48, 0x82, 0x28);
            return;
        }
        goto block_73;
    }
block_73:
    if (((D_8002D424 & 1) || ((func_802C4308() != 0) && ((*__base_D_8002D420) & 1))) && (func_802C7FF4() != 0)) {
        if ((*(s16 *)((s8 *)D_80075518 + 4)) == 0x43) {
            func_802C8724(&D_80075568, &D_80075518);
            return;
        }
        if ((*(s16 *)((s8 *)D_80075518 + 4)) == 0x42) {
            func_802C8724(&D_80075568, &D_80075518);
            return;
        }
        if ((((struct __rows___base_D_209890_34 *)__base_D_209890)->e[D_80074BB0].m8) == 0) {
            func_802C8724(&D_80075568, &D_80075518);
            return;
        }
        func_8023DF7C(&D_80075568, &D_80075518, 0x1F, 0xA, 0x28, 2);
        goto block_87;
    }
block_87:
    if ((var_s2 == 0) && (var_s1 == 0)) {
        func_8023DF7C(&D_80075568, &D_80075518, 0x12, 0xA, 0x28, 2);
        (*(s16 *)((s8 *)D_80075518 + 0x22)) = 0x40;
    }
    if (D_8002D424 & 2) {
        if ((*(s16 *)((s8 *)D_80075518 + 4)) == 0x41) {
            func_802C87E0(&D_80075568, &D_80075518);
            return;
        }
        if ((*(s16 *)((s8 *)D_80075518 + 4)) == 0x43) {
            do { func_802C87E0(&D_80075568, &D_80075518); } while (0);
            return;
        }
        if ((*(s16 *)((s8 *)D_80075518 + 4)) == 0x42) {
            func_8023DF7C(&D_80075568, &D_80075518, 0x46, 0xA, 0, 2);
        }
    }
}
