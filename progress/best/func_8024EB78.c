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

s32 func_80109918(void *, M2C_UNK, M2C_UNK);        /* extern */
M2C_UNK func_80109A1C(s32, s32 *, void *);          /* extern */
M2C_UNK func_8026E4CC(void *, M2C_UNK, void *);     /* extern */
extern s32 D_8005276C;
extern M2C_UNK D_80052770;
extern s32 D_80072C28;

void func_8024EB78(void *arg0) {
    s16 temp_v1;
    s32 temp_a0;
    s32 temp_s1;
    s32 temp_v1_2;
    void *temp_a2;
    void *temp_s0;
    void *temp_s2;

    if ((D_80072C28 != D_8005276C) && (temp_s2 = M2C_FIELD(arg0, M2C_UNK **, 8), D_80072C28 = D_8005276C, temp_v1 = M2C_FIELD(temp_s2, s16 *, 0x7A), (temp_v1 != 0x7F)) && (temp_v1 == 1)) {
        temp_s0 = M2C_FIELD(temp_s2, M2C_UNK **, 0x6C);
        temp_s1 = M2C_FIELD(temp_s0, s32 *, 0);
        temp_a2 = M2C_FIELD(M2C_FIELD(temp_s2, M2C_UNK **, 0x68), M2C_UNK **, 0x10);
        if (temp_s1 != temp_v1) {
            if (temp_s1 != 0) {
                if (temp_s1 != 2) {
                    return;
                }
                func_8026E4CC(temp_s2, 0x7F, temp_a2);
                M2C_FIELD(temp_s2, s16 *, 0x7A) = (s16) temp_s1;
            } else {
                M2C_FIELD(temp_s0, s32 *, 0) = (s32) temp_v1;
                M2C_FIELD(temp_s0, s32 *, 4) = 0x168;
                M2C_FIELD(temp_a2, M2C_UNK32 *, 0x1C) = (M2C_UNK32) *(M2C_UNK32 *)0x2030BC;
                M2C_FIELD(temp_s0, s32 *, 8) = func_80109918(temp_s2 + 0x24, 0x7F, 0x17B);
            }
        } else {
            temp_v1_2 = M2C_FIELD(temp_s0, s32 *, 4) - M2C_FIELD(&D_80052770, s32 *, 4);
            M2C_FIELD(temp_s0, s32 *, 4) = temp_v1_2;
            if (temp_v1_2 < 0) {
                M2C_FIELD(temp_a2, M2C_UNK32 *, 0x1C) = 0;
                temp_a0 = M2C_FIELD(temp_s0, s32 *, 8);
                M2C_FIELD(temp_s0, s32 *, 0) = 2;
                if (temp_a0 != 0) {
                    func_80109A1C(temp_a0, &D_80072C28, temp_a2);
                }
                M2C_FIELD(temp_s0, s32 *, 8) = 0;
            }
        }
    }
}
