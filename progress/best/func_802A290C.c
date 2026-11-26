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

s32 func_80241504(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK32 *, f32); /* extern */
extern s8 D_80036B18;
extern void *D_8007AFF8;
extern M2C_UNK D_8007BAE8;
extern M2C_UNK D_8007BB10;
extern M2C_UNK D_8007BBC0;

void func_802A290C(void *arg0) {
    M2C_UNK32 sp18;
    M2C_UNK32 sp1C;
    M2C_UNK32 sp20;
    M2C_UNK32 *temp_a3;
    f32 temp_fs0;
    s32 var_s1;
    void *temp_s0;
    void *temp_s2;
    void *var_s0;

    temp_a3 = M2C_FIELD(arg0, M2C_UNK32 **, 8);
    if ((temp_a3 != NULL) && (temp_s0 = M2C_FIELD(temp_a3, M2C_UNK **, 0x6C), D_8007AFF8 = temp_s0, ((M2C_FIELD(temp_s0, s32 *, 0x44) & 0x08000000) != 0)) && (func_80241504(&D_8007BAE8, &D_8007BBC0, 0x40000000, temp_a3, (f32) M2C_FIELD(M2C_FIELD(temp_a3, M2C_UNK **, 0x64), u16 *, 0x12)) != 0)) {
        temp_s2 = M2C_FIELD(temp_s0, M2C_UNK **, 0x10C);
        if (temp_s2 == NULL) {
            D_80036B18 = 1;
            return;
        }
        var_s1 = 0;
        if (M2C_FIELD(temp_s2, s16 *, 0x3E) > 0) {
            temp_fs0 = *(f32 *)0x216060;
            var_s0 = M2C_FIELD(temp_s2, s32 *, 0x40) + 0x2C;
            do {
                sp18 = M2C_FIELD(var_s0, M2C_UNK32 *, -8);
                sp1C = M2C_FIELD(var_s0, M2C_UNK32 *, -4);
                sp20 = M2C_FIELD(var_s0, M2C_UNK32 *, 0);
                if (func_80241504(&D_8007BAE8, &D_8007BBC0, 0x40000000, &sp18, temp_fs0) == 0) {
                    var_s0 += 0x40;
                } else {
                    M2C_FIELD(&D_8007BB10, M2C_UNK32 *, 0) = sp18;
                    M2C_FIELD(&D_8007BB10, M2C_UNK32 *, 4) = sp1C;
                    M2C_FIELD(&D_8007BB10, M2C_UNK32 *, 8) = sp20;
                    D_80036B18 = 1;
                }
                var_s1 += 1;
            } while ((var_s1 & 0xFFFF) < M2C_FIELD(temp_s2, s16 *, 0x3E));
        }
    }
}
