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
M2C_UNK func_80109A1C(s32);                         /* extern */
M2C_UNK func_8023B630(void *, void *, void *);      /* extern */
extern f32 D_80074BC0;
extern void *D_80075510;

void func_80258994(void *arg0) {
    f32 temp_f0;
    f32 temp_f3;
    s32 temp_s2;
    void *temp_s0;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x6C);
    temp_s2 = M2C_FIELD(temp_s0, s32 *, 0);
    if (temp_s2 != 1) {
        if (temp_s2 >= 2) {
            if (temp_s2 != 2) {
                return;
            }
            temp_f0 = M2C_FIELD(temp_s0, f32 *, 8) + (D_80074BC0 * *(f32 *)0x203830);
            temp_f3 = *(f32 *)0x203834;
            M2C_FIELD(temp_s0, f32 *, 8) = temp_f0;
            if (temp_f3 <= temp_f0) {
                M2C_FIELD(temp_s0, f32 *, 8) = temp_f3;
                M2C_FIELD(temp_s0, s32 *, 0) = 0;
                func_80109A1C(M2C_FIELD(temp_s0, s32 *, 0x10));
            }
            M2C_FIELD(D_80075510, s16 *, 0x16) = (s16) temp_s2;
            M2C_FIELD(temp_s1, f32 *, 0x18) = (f32) (M2C_FIELD(temp_s0, f32 *, 4) + M2C_FIELD(temp_s0, f32 *, 8));
            func_8023B630(temp_s1 + 0x18, temp_s1 + 0x34, temp_s1 + 0x24);
        } else {
            if (temp_s2 != 0) {
                return;
            }
            M2C_FIELD(temp_s0, s32 *, 0) = 1;
            M2C_FIELD(temp_s0, f32 *, 4) = (f32) M2C_FIELD(temp_s1, f32 *, 0x18);
            M2C_FIELD(temp_s1, s16 *, 0x7A) = 0;
        }
    } else if (M2C_FIELD(temp_s1, s16 *, 0x7A) == temp_s2) {
        M2C_FIELD(temp_s0, f32 *, 8) = 0.0f;
        M2C_FIELD(temp_s0, s32 *, 0) = 2;
        M2C_FIELD(temp_s1, s16 *, 0x7A) = 0;
        M2C_FIELD(D_80075510, s16 *, 0x16) = 2;
        M2C_FIELD(temp_s0, s32 *, 0x10) = func_80109918(temp_s1 + 0x24, 0x7F, 0x17B);
    }
}
