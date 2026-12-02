#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
extern float D_8007BB18;
extern float D_8007BB10;
extern float D_8007BB14;
extern short D_8007551C;
extern int D_80075548;
extern int D_8006A588;
extern float D_8006A590;
extern float D_8006A594;
extern float D_8006A598;
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

s32 func_8023E724();
s32 func_802401D0(s32, s32, f32);
s32 func_802645F0();
s32 func_80265E80();
s32 func_8026B618();
s32 func_8026B718();
s32 func_802A5EC4();
extern char D_21790C[];
extern char D_80030E8C[];
extern char D_80030E98[];
extern s32 D_800458F0;
extern void *D_8005EA2C;
extern char D_8006A510[];
extern s32 D_8006A5B4;
extern s32 D_800752D0;
extern char D_80075518[];
extern char D_80075568[];
extern char D_8007558C[];
extern char D_80075598[];
extern char D_8007BDE8[];

typedef struct { f32 x, y, z; } F32x3;
void func_8026554C(s32 arg0) {
    s32 sp18[3];
    f32 sp28[3];
    f32 sp38[3];
    s32 *var_a0;
    s32 *var_a2;
    s32 var_a1;
    f32 temp_f20;
    f32 temp_f4;
    f32 temp_f9;
    f32 var_f9;
    s32 *var_v0;
    void *temp_v0;
    s32 temp;
    s8 *temp2;

    switch (arg0) {
        default:
            var_v0 = (s32 *)0x80070000;
            break;
        case 0:
            var_a2 = D_80030E8C;
            var_a1 = 9;
            func_8023E724(D_80075518, var_a1, var_a2, sp28);
            var_v0 = &D_800752D0;
            break;
        case 1:
            var_v0 = (s32 *)0x80070000;
            var_a1 = 0xD;
            var_a2 = D_80030E98;
            func_8023E724(D_80075518, var_a1, var_a2, sp28);
            var_v0 = &D_800752D0;
            break;
    }
    temp_f20 = *(f32 *)0x20DEC0;
    sp18[0] = 0;
    sp18[1] = 0;
    sp18[2] = temp_f20;
    temp = *var_v0;
    if (temp != 0) {
        f32 var_f9_arm;
        *(F32x3 *)&sp28[0] = *(F32x3 *)((char *)(D_8005EA2C) + 0x0);
        __repair_rows: { func_80265E80(sp28, arg0); }
if (0) goto __repair_rows;
        var_f9_arm = D_8007BB18 - sp28[2];
        sp38[2] = var_f9;
        sp38[0] = D_8007BB10 - sp28[0];
        sp38[1] = D_8007BB14 - sp28[1];
    } else {
        if (*(s32 *)((arg0 * 4) + D_8007BDE8) != 0) {
            func_802645F0(arg0, sp38, sp28);
            sp38[0] *= temp_f20;
            sp38[1] *= temp_f20;
            sp38[2] *= temp_f20;
        } else {
            f32 var_f9_a1;
            temp_v0 = D_80075598 + 4;
            temp2 = (s8 *)sp18;
            temp_f9 = (*(f32 *)(temp2 + 4));
            temp_f4 = (*(f32 *)(temp2 + 8));
            var_f9_a1 = (temp_f9 * (*(f32 *)((s8 *)temp_v0 + 0x1C))) + (temp_f4 * (*(f32 *)((s8 *)temp_v0 + 0x20)));
            sp38[2] = var_f9_a1;
            sp38[0] = (temp_f9 * (*(f32 *)((s8 *)temp_v0 + 4))) + (temp_f4 * (*(f32 *)((s8 *)temp_v0 + 8)));
            sp38[1] = (temp_f9 * (*(f32 *)((s8 *)temp_v0 + 0x10))) + (temp_f4 * (*(f32 *)((s8 *)temp_v0 + 0x14)));
        }
    }
    if (!((*(u16 *)((s8 *)((D_8007551C * 0x38) + D_80075548) + 4)) & 0x20)) {
        D_8006A5B4 = 3;
        if (D_800458F0 != 0) {
            var_a0 = D_80075568;
        
        func_802401D0(var_a0, sp28, 1.0f);} else {
            var_a0 = D_8007558C;
        
        func_802401D0(var_a0, sp28, 1.0f);}
        if (D_8006A588 != 0) {
            sp28[0] = D_8006A590;
            sp28[1] = D_8006A594;
            sp28[2] = D_8006A598;
        }
    }
    func_802A5EC4(sp28, sp38, D_21790C, 0, 0, 0);
    func_802A5EC4(sp28, sp38, D_21790C + 0x120, 0, 0, 0);
    func_8026B618(arg0, 1);
    func_8026B718(arg0, 0);
}
