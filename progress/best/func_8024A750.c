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
s32 func_80109A78();
f32 func_8023B800();
extern s32 D_80030C58;

void func_8024A750(void *arg0) {
    f32 temp_fv0;
    f32 var_fs0;
    s16 temp_v0;
    s32 temp_s2;
    s32 temp_v1;
    s32 var_v0;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s1;
    void *temp_s3;
    void *var_s0;
    void *var_s2;

    temp_s3 = M2C_FIELD(arg0, s32 **, 8);
    temp_s1 = M2C_FIELD(temp_s3, s32 **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s1, s32 *, 0);
    var_fs0 = 0.0f;
    var_s2 = NULL;
    switch (temp_v1) {                              /* switch 1; irregular */
        var_s0 = *(s32 *)*(s32 *)((M2C_FIELD(temp_s3, s8 *, 0x71) * 4) + D_80030C58);
        if (var_s0 != NULL) {
            do {
                if ((M2C_FIELD(var_s0, s32 *, 0x18) == 2) && (M2C_FIELD(var_s0, s16 *, 0x14) == 0x151) && ((var_s2 = M2C_FIELD(var_s0, s32 **, 8), temp_fv0 = func_8023B800(temp_s3 + 0x24, var_s2 + 0x24), (M2C_FIELD(temp_s1, s32 **, 0xC) == NULL)) || (temp_fv0 < var_fs0))) {
                    M2C_FIELD(temp_s1, s32 **, 0xC) = var_s2;
                    var_fs0 = temp_fv0;
                }
                var_s0 = M2C_FIELD(var_s0, s32 **, 0);
            } while (var_s0 != NULL);
        }
        if (var_s2 != NULL) {
            M2C_FIELD(temp_s1, s32 *, 0) = 1;
            M2C_FIELD(temp_s1, s32 **, 0xC) = var_s2;
            M2C_FIELD(temp_s1, s32 *, 4) = (s32) M2C_FIELD(temp_s3, s16 *, 0x7A);
            M2C_FIELD(temp_s3, s16 *, 0x7A) = 0;
            return;
        }
        return;
        temp_v0 = M2C_FIELD(temp_s3, s16 *, 0x7A);
        if (temp_v0 == temp_v1) {
            temp_s2 = M2C_FIELD(temp_s1, s32 *, 4);
            if (temp_s2 != temp_v0) {
                switch (temp_s2) {                  /* switch 2; irregular */
                    temp_s0 = temp_s3 + 0x24;
                    func_80109318(0xDB, temp_s0, 0);
                    M2C_FIELD(temp_s1, s32 *, 8) = func_80109318(0xE3, temp_s0, 1);
                    var_v0 = 2;
                    goto block_32;
                    temp_s0_2 = temp_s3 + 0x24;
                    func_80109318(-1, temp_s0_2, 0);
                    M2C_FIELD(temp_s1, s32 *, 8) = func_80109318(-1, temp_s0_2, 1);
                    M2C_FIELD(temp_s1, s32 *, 0) = temp_s2;
                    return;
                }
            } else {
                temp_s0_3 = temp_s3 + 0x24;
                func_80109318(-1, temp_s0_3, 0);
                M2C_FIELD(temp_s1, s32 *, 8) = func_80109318(-1, temp_s0_3, 1);
                var_v0 = 2;
block_32:
                M2C_FIELD(temp_s1, s32 *, 0) = var_v0;
            }
        }
        break;
        if (*M2C_FIELD(M2C_FIELD(temp_s1, s32 **, 0xC), s32 **, 0x6C) == 6) {
            func_80109A78(M2C_FIELD(temp_s1, s32 *, 8));
            var_v0 = 3;
            goto block_32;
        }
        break;
    }
}
