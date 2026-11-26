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

s32 func_8026F6BC();
extern char D_209890[];
extern char D_212078[];
extern u8 D_80052777;
extern s32 D_80074BB0;
extern void *D_8007AFF8;

void func_80275D50(s32 arg0, s32 arg1) {
    s32 temp_s1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a0;
    s32 var_a0_3;
    s32 var_a0_4;
    s32 var_a1;
    s32 var_v0;
    void **var_a1_2;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_v1;
    void *var_a0_2;

    var_a1 = arg1;
    temp_s1 = var_a1;
    if (M2C_FIELD(((D_80074BB0 * 0x34) + D_209890), s16 *, 8) == 1) {
        if (M2C_FIELD(D_8007AFF8, s16 *, 0x5A) < M2C_FIELD(((M2C_FIELD(D_8007AFF8, u8 *, 0x40) * 0x6C) + D_212078), s16 *, 6)) {
            var_a0 = arg0 & 0xFF;
            var_v0 = M2C_FIELD(D_8007AFF8, s32 *, 0x48) | 0x28000;
        } else {
            var_a1 = 0xFFFF7FFF;
            var_a0 = temp_s1 & 0xFF;
            var_v0 = M2C_FIELD(D_8007AFF8, s32 *, 0x48) & 0xFFFF7FFF & 0xFFFDFFFF;
        }
        M2C_FIELD(D_8007AFF8, s32 *, 0x48) = var_v0;
        func_8026F6BC(var_a0, (void **) var_a1, D_8007AFF8);
        var_a1_2 = (void **)0x80080000;
        goto block_7;
    }
    var_a1_2 = &D_8007AFF8;
    var_a0_2 = D_8007AFF8;
    if (M2C_FIELD(var_a0_2, s32 *, 0x48) & 0x10000) {
        M2C_FIELD(var_a0_2, s8 *, 0x58) = 7;
        M2C_FIELD(D_8007AFF8, s8 *, 0x57) = 1;
        var_a1_2 = &D_8007AFF8;
block_7:
        var_a0_2 = *var_a1_2;
    }
    if ((M2C_FIELD(var_a0_2, s8 *, 0x57) != 0) && (M2C_FIELD(var_a0_2, s8 *, 0x57) = (s8) ((u8) M2C_FIELD(var_a0_2, s8 *, 0x57) - D_80052777), temp_v1 = *var_a1_2, (M2C_FIELD(temp_v1, s8 *, 0x57) <= 0))) {
        M2C_FIELD(temp_v1, u8 *, 0x58) -= 1;
        temp_a0 = *var_a1_2;
        if ((s8) M2C_FIELD(temp_a0, u8 *, 0x58) != 0) {
            M2C_FIELD(temp_a0, s8 *, 0x57) = (s8) M2C_FIELD(temp_a0, u8 *, 0x58);
            temp_a0_2 = *var_a1_2;
            temp_v1_2 = M2C_FIELD(temp_a0_2, s32 *, 0x48);
            if (temp_v1_2 & 0x20000) {
                M2C_FIELD(temp_a0_2, s32 *, 0x48) = (s32) (temp_v1_2 & 0xFFFDFFFF);
                var_a0_3 = temp_s1 & 0xFF;
            } else {
                M2C_FIELD(temp_a0_2, s32 *, 0x48) = (s32) (temp_v1_2 | 0x20000);
                var_a0_3 = arg0 & 0xFF;
            }
            func_8026F6BC(var_a0_3, (void **)0x20000);
        } else {
            temp_v1_3 = M2C_FIELD(temp_a0, s32 *, 0x48);
            if (temp_v1_3 & 0x8000) {
                M2C_FIELD(temp_a0, s32 *, 0x48) = (s32) (temp_v1_3 | 0x20000);
                var_a0_4 = arg0 & 0xFF;
            } else {
                M2C_FIELD(temp_a0, s32 *, 0x48) = (s32) (temp_v1_3 & 0xFFFDFFFF);
                var_a0_4 = temp_s1 & 0xFF;
            }
            func_8026F6BC(var_a0_4, var_a1_2);
            M2C_FIELD(D_8007AFF8, s8 *, 0x58) = 0;
            M2C_FIELD(D_8007AFF8, s8 *, 0x57) = 0;
        }
    }
}
