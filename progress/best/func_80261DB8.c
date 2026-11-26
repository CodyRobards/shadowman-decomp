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

s32 func_80109918();
s32 func_80113AD0();
s32 func_8011BA20();
s32 func_80233CD8();
void *func_8025BA08();
s32 func_8026D7D0();
s32 func_8026E2F4();
s32 func_802D0B28();
s32 func_802D20C0();
extern char D_203A10[];
extern char D_209890[];
extern char D_20DC7C[];
extern char D_20DC88[];
extern s32 D_8005E9EC;
extern s32 D_8005EA14;
extern void *D_80072CB0;
extern char D_80073330[];
extern void *D_80073360;
extern s32 D_80074BB0;

s32 func_80261DB8(void *arg0, s32 arg1) {
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp28;
    f32 sp2C;
    s32 sp30;
    s32 var_a0;
    s32 var_a2;
    s16 temp_a1;
    s16 temp_v1;
    s32 temp_s0;
    s32 temp_v0;
    s32 var_a0_2;
    s32 var_a2_3;
    s32 var_v0;
    void *temp_v0_2;
    void *var_a2_2;

    sp18 = M2C_FIELD(arg0, f32 *, 4);
    sp1C = M2C_FIELD(arg0, f32 *, 8);
    sp20 = M2C_FIELD(arg0, f32 *, 0xC);
    sp28 = (f32) M2C_FIELD(arg0, s32 *, 0x10);
    sp2C = (f32) M2C_FIELD(arg0, s32 *, 0x14);
    sp30 = 0;
    if (arg1 == 0x71) {
        temp_v1 = M2C_FIELD(arg0, s16 *, 0x24);
        if (temp_v1 == 0x17) {
            var_a0 = 0x9B;
            goto block_5;
        }
        if (temp_v1 == 5) {
            var_a0 = 0x9C;
block_5:
            if (func_8026E2F4(var_a0) != 0) {
                goto block_6;
            }
            goto block_8;
        }
        goto block_8;
    }
block_8:
    if (arg1 == 0x171) {
        var_v0 = 0;
        if (func_8026E2F4(0xA0) == 0) {
            goto block_11;
        }
        /* Duplicate return node #36. Try simplifying control flow for better match */
        return var_v0;
    }
block_11:
    temp_v0 = func_80233CD8(D_8005EA14, M2C_FIELD(arg0, s16 *, 0x24));
    D_8005E9EC = temp_v0;
    if (temp_v0 != 0) {
        func_802D0B28(D_8005EA14, M2C_FIELD(arg0, s16 *, 0x24), 1);
        temp_v0_2 = func_8025BA08(&sp18, &sp28, arg1, M2C_FIELD(arg0, s32 *, 0x18), M2C_FIELD(arg0, s32 *, 0x1C), (arg1 * 0x2C) + D_203A10);
        if (temp_v0_2 != NULL) {
            if (M2C_FIELD(temp_v0_2, s16 *, 0x16) != 0x10) {
                func_802D20C0(arg1, temp_v0_2);
                if (arg1 == 0x19B) {
                    func_8011BA20(D_80073330, 0, 0x18);
                    D_80072CB0 = temp_v0_2;
                }
                if (func_8026D7D0(D_20DC7C) == M2C_FIELD(arg0, s32 *, 0x20)) {
                    var_a2 = 0x169;
                    var_a0_2 = M2C_FIELD(temp_v0_2, s32 *, 8) + 0x24;
                    goto block_22;
                }
                if (func_8026D7D0(D_20DC88) == M2C_FIELD(arg0, s32 *, 0x20)) {
                    temp_s0 = M2C_FIELD(temp_v0_2, s32 *, 8);
                    var_a0_2 = temp_s0 + 0x24;
                    if (func_80113AD0() & 0x100) {
                        var_a2 = 0x104;
                    } else {
                        var_a2 = -1;
                    }
block_22:
                    func_80109918(var_a0_2, 0x7F, var_a2);
                }
                if (arg1 == 0x144) {
                    D_80073360 = temp_v0_2;
                }
            }
            var_a2_2 = NULL;
            if (arg1 == 0x25) {
                var_a2_3 = 0x26;
                goto block_31;
            }
            if ((arg1 == 0x1F7) && (M2C_FIELD(((D_80074BB0 * 0x34) + D_209890), s16 *, 8) == 1)) {
                var_a2_3 = 0x1F8;
block_31:
                var_a2_2 = func_8025BA08(&sp18, &sp28, var_a2_3, M2C_FIELD(arg0, s32 *, 0x18));
            }
            if (var_a2_2 != NULL) {
                temp_a1 = M2C_FIELD(temp_v0_2, s16 *, 0x16);
                if (temp_a1 == 0x10) {
                    M2C_FIELD(var_a2_2, s16 *, 0x16) = temp_a1;
                }
            }
        }
        var_v0 = 1;
        return var_v0;
    }
block_6:
    return 0;
}
