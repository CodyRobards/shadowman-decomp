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

s32 func_80108B30(M2C_UNK);                         /* extern */
M2C_UNK func_801186D0(M2C_UNK *, M2C_UNK *, s16);   /* extern */
M2C_UNK func_80229178(M2C_UNK, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8026E4E8();    /* extern */
extern M2C_UNK D_201D7C;
extern s32 D_80052768;
extern s32 D_80059690;
extern f32 D_80074BC0;
extern s32 D_80074BF4;

void func_80229320(void *arg0) {
    M2C_UNK sp10;
    f32 temp_f0;
    f32 temp_f20;
    s16 temp_v1;
    s32 var_v0;
    void *temp_s0;

    if (D_80074BF4 & 1) {
        temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 8);
        temp_v1 = M2C_FIELD(temp_s0, s16 *, 0x7A);
        if (temp_v1 == 1) {
            temp_f0 = M2C_FIELD(temp_s0, f32 *, 0x10) - D_80074BC0;
            M2C_FIELD(temp_s0, f32 *, 0x10) = temp_f0;
            M2C_FIELD(temp_s0, s16 *, 0x7A) = 0;
            D_80059690 = D_80052768;
            if (temp_f0 <= 0.0f) {
                temp_f20 = *(f32 *)0x201DA8;
                if ((M2C_FIELD(temp_s0, f32 *, 0x14) != temp_f20) && (func_80108B30(-3) == 0)) {
                    M2C_FIELD(temp_s0, s16 *, 0x7A) = -3;
                    func_8026E4E8(temp_s0 + 0x24, 0);
                    func_801186D0(&sp10, &D_201D7C, M2C_FIELD(temp_s0, s16 *, 0x7C));
                    func_80229178(0, &sp10, 1, 0x7F);
                    M2C_FIELD(temp_s0, f32 *, 0x14) = temp_f20;
                }
            }
        } else if (temp_v1 != -3) {
            var_v0 = D_80052768 - D_80059690;
            if (var_v0 < 0) {
                var_v0 = -var_v0;
            }
            if ((var_v0 >= 0xD) && (M2C_FIELD(temp_s0, f32 *, 0x10) != M2C_FIELD(temp_s0, f32 *, 0xC))) {
                M2C_FIELD(temp_s0, s16 *, 0x7A) = -3;
                func_8026E4E8(temp_s0 + 0x24, 0, -3);
                M2C_FIELD(temp_s0, f32 *, 0x14) = *(f32 *)(f32 *)0x201DAC;
            }
        }
    }
}
