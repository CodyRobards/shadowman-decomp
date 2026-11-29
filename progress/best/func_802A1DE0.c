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

M2C_UNK func_80239C38(void *, M2C_UNK *);           /* extern */
M2C_UNK func_8025DCDC(u8, u8, u8, u8);              /* extern */
M2C_UNK func_8025DD7C(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_80296738(s32);                             /* extern */
s32 func_802968C0(s32, s32);                        /* extern */
extern M2C_UNK D_8002C63C;
extern M2C_UNK D_8007DB88;

#define sp10 (*(s32 *)(sp + 0x10))
#define sp28 (*(f32 *)(sp + 0x28))
#define sp2C (*(f32 *)(sp + 0x2C))
#define sp30 (*(f32 *)(sp + 0x30))
#define sp34 (*(s32 *)(sp + 0x34))
#define sp38 (*(s32 *)(sp + 0x38))
#define sp3C (*(s32 *)(sp + 0x3C))
#define sp40 (*(f32 *)(sp + 0x40))
#define sp44 (*(s32 *)(sp + 0x44))
#define sp74 (*(s32 *)(sp + 0x74))
#define sp78 (*(s32 *)(sp + 0x78))
#define sp7C (*(s32 *)(sp + 0x7C))
#define sp80 (*(u8 *)(sp + 0x80))
#define sp90 (*(s32 *)(sp + 0x90))
#define spA0 (*(s32 *)(sp + 0xA0))
#define unkspA3 (*(s32 *)(sp + 0xA3))
#define spA4 (*(s32 *)(sp + 0xA4))
#define unkspA7 (*(s32 *)(sp + 0xA7))
void func_802A1DE0(void *arg0) {
    u8 sp[184];
    M2C_UNK var_a1;
    M2C_UNK var_a2;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0_4;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    s32 temp_v0;
    s32 var_v1;
    
    void *var_a0;

    temp_fv0 = M2C_FIELD(arg0, f32 *, 0x54) - M2C_FIELD(&D_8007DB88, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x54) = temp_fv0;
    if (temp_fv0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
    }
    temp_v0 = func_80296738(M2C_FIELD(((M2C_FIELD(arg0, s32 *, 0x6C) * 0x10) + &D_8002C63C), s32 *, 8));
    sp90 = temp_v0;
    if (temp_v0 != 0) {
        sp34 = M2C_FIELD(arg0, s32 *, 0);
        sp38 = M2C_FIELD(arg0, s32 *, 4);
        sp3C = M2C_FIELD(arg0, s32 *, 8);
        sp30 = 0.0f;
        sp2C = 0.0f;
        sp28 = 0.0f;
        sp40 = M2C_FIELD(arg0, f32 *, 0x4C);
        sp80 = 0xFF;
        sp74 = func_802968C0(M2C_FIELD(arg0, s32 *, 0x6C), M2C_FIELD(arg0, s32 *, 0x58));
        sp7C = 0;
        sp78 = 0;
        temp_fv0_2 = M2C_FIELD(arg0, f32 *, 0xC);
        temp_fv0f = *(f32 *)0x215FB0;
        if (temp_fv0f <= temp_fv0_2) {
            var_v1 = (s32) (temp_fv0_2 - temp_fv0f) | 0x80000000;
            var_a0 = arg0 + 0x24;
        } else {
            var_v1 = (s32) temp_fv0_2;
            var_a0 = arg0 + 0x24;
        }
        sp80 = (u8) var_v1;
        func_80239C38(var_a0, &sp44);
        if (!(M2C_FIELD(arg0, u8 *, 0x72) & 2)) {
            temp_fv0_3 = M2C_FIELD(arg0, f32 *, 0xC);
            temp_fv0f_2 = *(f32 *)0x215FB4;
            if (temp_fv0f_2 <= temp_fv0_3) {
                temp_v0 = (s32) (temp_fv0_3 - temp_fv0f_2) | 0x80000000;
            } else {
                temp_v0 = (s32) temp_fv0_3;
            }
            var_a1 = 2;
            var_a2 = 6;
            spA0 = temp_v0;
            sp80 = unkspA3;
          func_8025DD7C(&sp10, var_a1, var_a2, 0);
        } else {
            temp_fv0_4 = M2C_FIELD(arg0, f32 *, 0xC);
            temp_fv0f_3 = *(f32 *)0x215FB8;
            if (temp_fv0f_3 > temp_fv0_4) {
                spA4 = (s32) temp_fv0_4;
            } else {
                spA4 = (s32) (temp_fv0_4 - temp_fv0f_3) | 0x80000000;
            }
            func_8025DCDC(unkspA7, unkspA7, unkspA7, unkspA7);
            var_a1 = 6;
            var_a2 = 0x46;
          func_8025DD7C(&sp10, var_a1, var_a2, 0);
        }
    }
}
