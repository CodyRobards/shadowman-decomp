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

M2C_UNK func_80109318(M2C_UNK, M2C_UNK *, M2C_UNK, f32); /* extern */
s32 func_80237428();                                /* extern */
extern s32 D_8002D2B4;
extern M2C_UNK D_8002DFD8;
extern M2C_UNK D_8002E008;
extern void *D_8005E9F0;
extern s32 D_80069738;
extern s32 D_800698A0;
extern f32 D_80074BC0;

void func_80259F34(void *arg0) {
    M2C_UNK *var_s2;
    f32 temp_a3;
    f32 temp_f0;
    f32 temp_f20;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_s4;
    void *temp_s0;
    void *temp_s1;
    void *var_s0;
    void *var_s3;

    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s0, s32 *, 0);
    if (temp_v1 != 1) {
        if (temp_v1 < 2) {
            if (temp_v1 != 0) {

            } else {
                M2C_FIELD(temp_s0, f32 *, 0x10) = (f32) M2C_FIELD(temp_s1, f32 *, 0x24);
                M2C_FIELD(temp_s0, f32 *, 0x14) = (f32) M2C_FIELD(temp_s1, f32 *, 0x28);
                M2C_FIELD(temp_s0, f32 *, 0x18) = (f32) M2C_FIELD(temp_s1, f32 *, 0x2C);
                M2C_FIELD(temp_s0, s32 *, 0) = 1;
                M2C_FIELD(temp_s1, s16 *, 0x7A) = 0;
            }
        } else if (temp_v1 != 2) {

        } else {
            temp_f0 = M2C_FIELD(temp_s1, f32 *, 0x2C) + (D_80074BC0 * *(f32 *)0x203914);
            M2C_FIELD(temp_s1, f32 *, 0x2C) = temp_f0;
            if (*(f32 *)0x203918 < (temp_f0 - M2C_FIELD(temp_s0, f32 *, 0x18))) {
                M2C_FIELD(temp_s1, s16 *, 0x7A) = 0;
                M2C_FIELD(temp_s0, s32 *, 0) = 1;
            }
        }
    } else if (M2C_FIELD(temp_s1, s16 *, 0x7A) == 1) {
        temp_a3 = M2C_FIELD(temp_s0, f32 *, 0x10);
        M2C_FIELD(temp_s1, f32 *, 0x24) = temp_a3;
        M2C_FIELD(temp_s1, f32 *, 0x28) = (f32) M2C_FIELD(temp_s0, f32 *, 0x14);
        M2C_FIELD(temp_s1, f32 *, 0x2C) = (f32) M2C_FIELD(temp_s0, f32 *, 0x18);
        M2C_FIELD(temp_s0, s32 *, 0) = 2;
        func_80109318(0x174, &D_8002E008, 0, temp_a3);
    }
    var_s4 = 0;
    if (M2C_FIELD(temp_s0, s32 *, 0) == 2) {
        temp_f20 = *(f32 *)0x20391C;
        var_s2 = &D_8002DFD8;
        var_s3 = temp_s0;
        do {
            var_s0 = M2C_FIELD(var_s3, M2C_UNK **, 0x2C);
            if ((M2C_FIELD(temp_s1, s8 *, 0x71) == D_8002D2B4) && (D_800698A0 == M2C_FIELD(D_8005E9F0, s32 *, 0x10))) {
                if ((var_s0 == NULL) || (M2C_FIELD(var_s0, s32 *, 0x2C) != arg0)) {
                    temp_v0 = func_80237428();
                    if (temp_v0 != -1) {
                        var_s0 = D_800698A0 + (temp_v0 * 0x5C);
                        M2C_FIELD(var_s3, M2C_UNK **, 0x2C) = var_s0;
                        M2C_FIELD(var_s0, M2C_UNK **, 0x2C) = arg0;
                        M2C_FIELD(var_s0, f32 *, 0x18) = temp_f20;
                        M2C_FIELD(var_s0, f32 *, 0x48) = temp_f20;
                        M2C_FIELD(var_s0, s16 *, 0) = 6;
                        M2C_FIELD(var_s0, f32 *, 0x10) = *(f32 *)(f32 *)0x203920;
                        M2C_FIELD(var_s0, f32 *, 0x14) = *(f32 *)(f32 *)0x203924;
                        M2C_FIELD(var_s0, s8 *, 0x1C) = 0xFF;
                        M2C_FIELD(var_s0, s8 *, 0x1D) = 0xFF;
                        M2C_FIELD(var_s0, s8 *, 0x1E) = 0xFF;
                        M2C_FIELD(var_s0, f32 *, 0x20) = (f32) M2C_FIELD(var_s0, f32 *, 4);
                        M2C_FIELD(var_s0, f32 *, 0x24) = (f32) M2C_FIELD(var_s0, f32 *, 8);
                        M2C_FIELD(var_s0, f32 *, 0x28) = (f32) M2C_FIELD(var_s0, f32 *, 0xC);
                    }
                }
                if (var_s0 != NULL) {
                    M2C_FIELD(var_s0, f32 *, 4) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x24) + M2C_FIELD(var_s2, f32 *, 0));
                    M2C_FIELD(var_s0, f32 *, 8) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x28) + M2C_FIELD(var_s2, f32 *, 4));
                    M2C_FIELD(var_s0, f32 *, 0xC) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x2C) + M2C_FIELD(var_s2, f32 *, 8));
                    goto block_22;
                }
            } else {
block_22:
                if (var_s0 != NULL) {
                    M2C_FIELD(var_s0, s32 *, 0x30) = (s32) (D_80069738 + 1);
                }
            }
            var_s2 += 3;
            var_s4 += 1;
            var_s3 += 4;
        } while (var_s4 < 3);
    }
}
