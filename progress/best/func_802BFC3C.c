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

extern int D_80075F50;
s32 func_8022C730();
s32 func_8023B8B8();
s32 func_802BF468();
s32 func_802BFAE8(f32);                         /* extern */
s32 func_802BFBB0(s32, f32);
extern char D_209890[];
extern s32 D_8004563C;
extern char D_80045640[];
extern char D_8004AE48[];
extern s32 D_80074BB0;
extern char D_80075560[];
extern s32 D_800755CC;
extern char D_80075F20[];

struct __rows_D_209890_34 { struct { char p0[0x8]; s16 m8; char pa[0x2a]; } e[1]; };
struct __rows_D_80045640_6 { struct { char p0[0x4]; s16 m4; } e[1]; };
void func_802BFC3C(void) {
    s32 *temp_s0;
    void *temp_v0;

    if (D_80075F50 & 0x20) {
        D_8004563C = 2;
    } else if (D_80075F50 & 0x40) {
        D_8004563C = 3;
    } else if (D_80075F50 & 0x80) {
        D_8004563C = 5;
    } else if (D_80075F50 & 0x100) {
        D_8004563C = 4;
    } else if (D_80075F50 & 0x200) {
        D_8004563C = 6;
    } else if ((((struct __rows_D_209890_34 *)D_209890)->e[D_80074BB0].m8) == 0) {
        D_8004563C = 1;
    } else {
        D_8004563C = 0;
    }
    { u8 *bp = D_80045640; temp_v0 = bp + D_8004563C * 6; }
    func_8023B8B8(D_8004AE48, M2C_FIELD(temp_v0, s16 *, 0), M2C_FIELD(temp_v0, s16 *, 2), &D_800755CC, D_80075560, 4);
    if (D_8004563C != 0) {
        temp_s0 = &D_800755CC - 0x64;
        M2C_FIELD(temp_s0, s32 *, 0x80) = func_8022C730((((struct __rows_D_80045640_6 *)D_80045640)->e[D_8004563C].m4), M2C_FIELD(temp_s0, s32 *, 0x80), 0);
    } else {
        func_802BF468(1);
    }
    if (D_80075F50 & 4) {
        func_802BFBB0(D_800755CC, 0.5f);
    }
    if (D_80075F50 & 0x400) {
        func_802BFAE8(*(f32 *)0x2181D4);
    }
}
