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

s32 func_80109318();
s32 func_80113AD0();
s32 func_80270090();
s32 func_80271F88();
s32 func_80272100();
s32 func_802753F0();
extern char D_212078[];
extern s32 D_8006A4FC;
extern void *D_8007AFF8;

s32 func_80275274(s32 arg0, s32 arg1, s32 arg2) {
    s16 temp_a0;
    s32 temp_ret;
    s32 temp_v1;
    s32 var_v0;
    u32 temp_a1;
    void *temp_v0;
    void *temp_v0_2;

    M2C_FIELD(D_8007AFF8, s8 *, 0x54) = 0xA;
    temp_v1 = M2C_FIELD(D_8007AFF8, s32 *, 0x44);
    if (!(temp_v1 & 0x1000)) {
        M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (temp_v1 | 0x1000);
        temp_ret = func_80113AD0(D_8007AFF8);
        temp_a1 = temp_ret % 100;
        var_v0 = 0;
        if ((u8) M2C_FIELD(((M2C_FIELD(D_8007AFF8, u8 *, 0x40) * 0x6C) + D_212078), u8 *, 0xF) < temp_a1) {
            func_80270090(arg2 & 0xFF, temp_a1, D_212078, MULT_HI(temp_ret, 0x51EB851F));
            temp_v0 = *(s32 *)((arg0 * 0x38) + M2C_FIELD(M2C_FIELD(D_8007AFF8, s32 **, 0x10C), s32 *, 0x30));
            if (temp_v0 == NULL) {
                return 0;
            }
            temp_v0_2 = M2C_FIELD(temp_v0, s32 **, 4);
            if (temp_v0_2 == NULL) {
                return 0;
            }
            temp_a0 = M2C_FIELD(temp_v0_2, s16 *, 2);
            if (temp_a0 != -1) {
                func_80109318(temp_a0, D_8006A4FC + 0x24, 0);
                return 0;
            }
            goto block_11;
        }
        /* Duplicate return node #13. Try simplifying control flow for better match */
        return var_v0;
    }
    M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (temp_v1 | 0x1000);
    func_80271F88(arg0);
    if ((func_80272100(arg2 & 0xFF) & 0xFF) != 1) {
block_11:
        return 0;
    }
    func_802753F0();
    var_v0 = 1;
    M2C_FIELD(D_8007AFF8, s32 *, 0x44) |= 0x40;
    return var_v0;
}
