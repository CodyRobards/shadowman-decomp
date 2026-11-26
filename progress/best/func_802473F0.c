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

M2C_UNK func_8023AFD0(s32);                         /* extern */
M2C_UNK func_8024727C(s32, s16);                    /* extern */
M2C_UNK func_8026AF1C(s16);                         /* extern */
M2C_UNK func_8026B17C(void *);                      /* extern */
M2C_UNK func_8026BA68(s16, M2C_UNK);                /* extern */
extern f32 D_80045440;
extern s32 D_80074BF4;
extern s32 D_800752D0;
extern s32 D_80075558;
extern M2C_UNK D_8007BEA8;
extern M2C_UNK D_8007DB78;

void func_802473F0(void *arg0) {
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv1f;
    s16 temp_a0;
    s32 temp_s0;
    void *temp_v0;

    if (D_800752D0 == 0) {
        if ((D_80074BF4 & 2) && (!(D_80045440 > 0.0f) || (temp_v0 = (M2C_FIELD(arg0, s16 *, 0x14) << 6) + D_80075558, temp_fv0f = M2C_FIELD(temp_v0, f32 *, 0x24) - M2C_FIELD(&D_8007BEA8, f32 *, 0), temp_fv1f = M2C_FIELD(temp_v0, f32 *, 0x28) - M2C_FIELD(&D_8007BEA8, f32 *, 4), temp_fv0 = M2C_FIELD(temp_v0, f32 *, 0x2C) - M2C_FIELD(&D_8007BEA8, f32 *, 8), !(((temp_fv0f * temp_fv0f) + (temp_fv1f * temp_fv1f) + (temp_fv0 * temp_fv0)) < D_80045440)))) {
            temp_a0 = M2C_FIELD(arg0, s16 *, 0x14);
            if (M2C_FIELD((temp_a0 + &D_8007DB78), u8 *, 0x2C) & 1) {
                func_8026B17C(arg0);
                func_8026AF1C(M2C_FIELD(arg0, s16 *, 0x14));
                goto block_6;
            }
            func_8026BA68(temp_a0, 0);
            temp_s0 = M2C_FIELD(arg0, s32 *, 8);
            func_8023AFD0(temp_s0);
            func_8024727C(temp_s0, M2C_FIELD(arg0, s16 *, 0x14));
        }
    } else {
block_6:
        func_8026BA68(M2C_FIELD(arg0, s16 *, 0x14), 0);
    }
}
