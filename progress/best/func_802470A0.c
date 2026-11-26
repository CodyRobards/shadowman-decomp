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

s32 func_802393D4();
void *func_8026A828();
s32 func_8026B618();
s32 func_8026B718();
extern char D_203A10[];
extern char D_2473F0[];
extern char D_8002DBD0[];
extern s32 D_80075510;
extern char D_8007558C[];
extern char D_8007DB78[];

void func_802470A0(s32 arg0, s32 arg1) {
    void *temp_a0;
    void *temp_s0;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v1;

    temp_v0 = func_8026A828(D_8007558C, D_8007558C - 0xC, arg0, 0, arg1);
    temp_s0 = (arg1 * 0x10) + D_8002DBD0;
    M2C_FIELD(temp_s0, s32 **, 0) = temp_v0;
    func_802393D4(temp_v0, D_80075510);
    M2C_FIELD(M2C_FIELD(temp_s0, s32 **, 0), s32 **, 0x10) = D_2473F0;
    M2C_FIELD(M2C_FIELD(temp_s0, s32 **, 0), s16 *, 0x14) = (s16) arg1;
    M2C_FIELD(temp_s0, s32 *, 4) = arg0;
    temp_a0 = M2C_FIELD(M2C_FIELD(temp_s0, s32 **, 0), s32 **, 8);
    temp_v1 = M2C_FIELD(temp_a0, s32 **, 0x64);
    M2C_FIELD(temp_v1, u16 *, 0x3C) &= 0xFFFB;
    if (arg1 == 1) {
        temp_v0_2 = (arg0 * 0x2C) + D_203A10;
        M2C_FIELD(temp_a0, s32 *, 0x18) = (s32) *(s32 *)0x202C50;
        M2C_FIELD(temp_a0, s32 *, 0x1C) = 0;
        M2C_FIELD(temp_a0, s32 *, 0x20) = 0;
        M2C_FIELD(temp_a0, f32 *, 0x24) = (f32) M2C_FIELD(temp_v0_2, f32 *, 0xC);
        M2C_FIELD(temp_a0, f32 *, 0x28) = (f32) -M2C_FIELD(temp_v0_2, f32 *, 0x10);
        M2C_FIELD(temp_a0, f32 *, 0x2C) = (f32) -M2C_FIELD(temp_v0_2, f32 *, 0x14);
        if (arg0 == 6) {
            M2C_FIELD(temp_a0, f32 *, 0x28) = *(f32 *)(f32 *)0x202C54;
        }
        if (arg0 == 0x14) {
            M2C_FIELD(temp_a0, f32 *, 0x28) = *(f32 *)(f32 *)0x202C58;
        }
        if (arg0 == 0x1D) {
            M2C_FIELD(temp_a0, f32 *, 0x28) = *(f32 *)(f32 *)0x202C5C;
        }
    } else {
        temp_v0_3 = (arg0 * 0x2C) + D_203A10;
        M2C_FIELD(temp_a0, s32 *, 0x18) = 0;
        M2C_FIELD(temp_a0, s32 *, 0x20) = 0;
        M2C_FIELD(temp_a0, s32 *, 0x1C) = (s32) *(s32 *)0x202C60;
        M2C_FIELD(temp_a0, f32 *, 0x24) = (f32) -M2C_FIELD(temp_v0_3, f32 *, 0xC);
        M2C_FIELD(temp_a0, f32 *, 0x28) = (f32) M2C_FIELD(temp_v0_3, f32 *, 0x10);
        M2C_FIELD(temp_a0, f32 *, 0x2C) = (f32) -M2C_FIELD(temp_v0_3, f32 *, 0x14);
        if (arg0 == 8) {
            M2C_FIELD(temp_a0, s32 *, 0x18) = (s32) *(s32 *)0x202C64;
        }
    }
    if (M2C_FIELD((arg1 + D_8007DB78), u8 *, 0x2C) & 1) {
        func_8026B618(arg1, 0);
        func_8026B718(arg1, -1);
    }
}
