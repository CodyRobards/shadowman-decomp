/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

s32 func_802255C0();                            /* extern */
s32 func_80246F50(s16, s32);                /* extern */
s32 func_8025E9CC(s32);                     /* extern */
s32 func_8025EA40(s32);                     /* extern */
s32 func_8025EAE0(s32 *, s32 *, s32, s32 *); /* extern */
s32 func_80268E6C(s32, s32);            /* extern */
s32 func_802C074C(s16, s32, s32);       /* extern */
extern s32 D_209890;
extern s8 D_8002C1BC;
extern s32 D_8002D424;
extern s32 D_8002DBD0;
extern s32 D_8002DBD4;
extern s32 D_8002DBE4;
extern s8 D_80030630[];
extern s16 D_80044E9A;
extern s32 D_80052778;
extern s32 D_80074BB0;
extern s32 D_80074C3A;
extern s32 D_80074C3C;
extern s32 D_80074C44;
extern s32 D_80075F58;

struct __rows___base_D_209890_34 { struct { char p0[0x8]; s16 m8; char pa[0x2a]; } e[1]; };
void func_8025E928(void) {
    s32 *__base_D_80030630;
    s32 *__base_D_80075F58;
    s32 *__base_D_8002DBD0;
    s32 *__base_D_209890;
    s16 temp_a0;
    s16 temp_a0_2;
    s16 temp_v0;
    s32 *__fence___base_D_209890;
    s8 *temp;

    func_802255C0();
    D_8002C1BC = 1;
    D_80052778 = D_80074C44;
    func_80268E6C(4, -0x7530);
    __base_D_80030630 = D_80030630;
    temp_a0 = *(((*(s8 *)((s8 *)&D_80074C3A + 0)) << 5) + (D_80030630));
    if (temp_a0 != D_8002DBD4) {
        if ((*(s8 *)((s8 *)&D_80074C3A + 0)) == -1) {
            func_80246F50(-1, 0);
            func_8025E9CC(-1);
            return;
        }
        func_80246F50(temp_a0, 0);
        func_802C074C(*(((*(s8 *)((s8 *)&D_80074C3A + 0)) << 5) + (D_80030630)), 0, 0);
        goto block_5;
    }
block_5:
    temp = (s8 *)&D_80074C3A;
    temp_a0_2 = *(((*(s8 *)(temp + 1)) << 5) + (D_80030630));
    if (temp_a0_2 != D_8002DBE4) {
        if ((*(s8 *)((s8 *)&D_80074C3A + 1)) == -1) {
            func_80246F50(-1, 1);
            func_8025EA40(-1);
            return;
        }
        func_80246F50(temp_a0_2, 1);
        func_802C074C(*(((*(s8 *)((s8 *)&D_80074C3A + 1)) << 5) + (D_80030630)), 1, 0);
        goto block_10;
    }
block_10:
    D_80074C3C = -1;
    __base_D_80075F58 = &D_80075F58;
    (*(s16 *)((s8 *)__base_D_80075F58 + 8)) = -1;
    (*(s16 *)((s8 *)__base_D_80075F58 + 0xA)) = -1;
    __base_D_209890 = &D_209890;
    if ((((struct __rows___base_D_209890_34 *)__base_D_209890)->e[D_80074BB0].m8) != 0) {
        if (*(((*(s8 *)((s8 *)&D_80074C3A + 0)) << 5) + (D_80030630)) == 0x19) {
            D_80074C3C = 0x19;
        }
        temp_v0 = *(((*(s8 *)((s8 *)&D_80074C3A + 1)) << 5) + (D_80030630));
        if (temp_v0 == 0x19) {
            D_80074C3C = (s32) temp_v0;
        }
        D_80044E9A = 0;
        D_8002D424 = 0;
        __base_D_8002DBD0 = &D_8002DBD0;
        (*(s32 *)((s8 *)__base_D_8002DBD0 + 0xC)) = 0;
        (*(s32 *)((s8 *)__base_D_8002DBD0 + 0x1C)) = 0;
    } else {
    }
}
