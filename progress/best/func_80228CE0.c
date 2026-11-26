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

M2C_UNK func_802214F8(u8 *, M2C_UNK *, s16, M2C_UNK, s32, s32, s32); /* extern */
u8 *func_80228CA0(M2C_UNK *, u8 *);                 /* extern */
M2C_UNK func_8022DDD0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
s32 func_8022DEA0(M2C_UNK);                         /* extern */
M2C_UNK func_8022F360();                            /* extern */
M2C_UNK func_8022FE7C(s32);                         /* extern */
extern M2C_UNK D_2286E8;
extern u16 D_8002C112;
extern s8 D_8002C1BC;
extern M2C_UNK D_8002D180;
extern M2C_UNK *D_80052778;
extern M2C_UNK D_80059670;
extern f32 D_80074BC0;
extern s32 D_8007BF58;

void func_80228CE0(void) {
    M2C_UNK sp20;
    f32 temp_fv0;
    f32 var_fs0;
    s32 var_s0;
    u8 **temp_s0;
    u8 *var_s1;

    var_s1 = M2C_FIELD(&D_80059670, u8 **, 4);
    temp_fv0 = M2C_FIELD(&D_80059670, f32 *, 8) - (D_80074BC0 * *(f32 *)0x201440);
    M2C_FIELD(&D_80059670, f32 *, 8) = temp_fv0;
    var_fs0 = temp_fv0 + M2C_FIELD(&D_80059670, f32 *, 0xC);
    if (*var_s1 == 0) {
        if (M2C_FIELD(&D_80059670, u8 *, 0x10) != 0) {
            if (!(func_8022DEA0(0) & 0xFF)) {
                func_8022F360();
                if (D_8007BF58 != 0) {
                    func_8022FE7C(D_8007BF58);
                    D_8007BF58 = 0;
                }
                D_8002C1BC = 1;
                D_80052778 = &D_2286E8;
            }
        } else {
            func_8022DDD0(0, 0xF0, 0, 0, 0);
            M2C_FIELD(&D_80059670, u8 *, 0x10) = 1U;
        }
    }
    __repair_rows: {
        var_s0 = 0;
        if (M2C_FIELD(var_s1, u8 *, 0) == 0x2F) {
            if (M2C_FIELD(var_s1, u8 *, 1) == 0x66) {
                var_s0 = 3;
                var_s1 += 2;
            }
        }
        var_s1 = func_80228CA0(&sp20, var_s1);
        temp_s0 = (var_s0 * 4) + &D_8002D180;
        func_802214F8(*temp_s0, &sp20, (s16) (s32) var_fs0, 0xFF, 0xFF, 0xFF, 0xFF);
        var_fs0 += (f32) (**temp_s0 & 0x7F);
        if (var_fs0 <= 0.0f) {
            M2C_FIELD(&D_80059670, u8 **, 4) = var_s1;
            M2C_FIELD(&D_80059670, f32 *, 0xC) = (f32) (M2C_FIELD(&D_80059670, f32 *, 0xC) + (f32) (**temp_s0 & 0x7F));
        }
    }
if (var_fs0 < (f32) D_8002C112) goto __repair_rows;
}
