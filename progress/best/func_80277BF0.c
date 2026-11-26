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

M2C_UNK func_8023B094();      /* extern */
M2C_UNK func_8023DF7C(void *, void *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
s32 func_8026E2F4(M2C_UNK);                         /* extern */
M2C_UNK func_8027363C(s32, M2C_UNK);                /* extern */
M2C_UNK func_80273BCC();                            /* extern */
extern M2C_UNK D_2142E8;
extern M2C_UNK D_2142F4;
extern s32 D_8002D4B4;
extern M2C_UNK D_800312D0;
extern void *D_8006A4FC;
extern void *D_8007AFF8;
extern void *D_8007B0B0;
extern void *D_8007B0B4;

void func_80277BF0(void *arg0) {
    s32 sp18;
    s32 sp1C;
    s32 sp20;
    s32 sp28;
    s32 sp2C;
    s32 sp30;
    s32 temp_s3;
    void *temp_a1;
    void *temp_s4;
    void *temp_s4_2;
    void *temp_v1;
    void *temp_v1_2;

    if ((func_8026E2F4(0x8A) == 0) && (temp_s4 = M2C_FIELD(arg0, M2C_UNK **, 8), (M2C_FIELD(temp_s4, s16 *, 0x7A) == 3))) {
        temp_s3 = D_8002D4B4;
        if (temp_s3 != 0) {
            if (temp_s3 != 1) {
                M2C_FIELD(temp_s4, s16 *, 0x7A) = 0;
                return;
            }
            M2C_FIELD(M2C_FIELD(D_8007B0B0, M2C_UNK **, 0x10C), M2C_UNK **, 0x34) = &D_800312D0;
            M2C_FIELD(M2C_FIELD(D_8007B0B0, M2C_UNK **, 0x10C), s16 *, 4) = -1;
            M2C_FIELD(M2C_FIELD(D_8007B0B0, M2C_UNK **, 0x10C), s16 *, 2) = -1;
            M2C_FIELD(M2C_FIELD(D_8007B0B0, M2C_UNK **, 0x10C), s16 *, 0) = -1;
            func_8023DF7C(D_8007B0B4, M2C_FIELD(D_8007B0B0, M2C_UNK **, 0x10C), 1, 0xA, 0xA, 2);
            temp_v1 = M2C_FIELD(D_8007B0B0, M2C_UNK **, 0x10C);
            M2C_FIELD(D_8007B0B0, s16 *, 0x90) = (s16) temp_s3;
            M2C_FIELD(temp_v1, u16 *, 0x1C) = (u16) (M2C_FIELD(temp_v1, u16 *, 0x1C) & 0xFFFD);
            sp18 = M2C_FIELD(&D_2142E8, s32 *, 0);
            sp1C = M2C_FIELD(&D_2142E8, s32 *, 4);
            sp20 = M2C_FIELD(&D_2142E8, s32 *, 8);
            sp28 = M2C_FIELD(&D_2142F4, s32 *, 0);
            sp2C = M2C_FIELD(&D_2142F4, s32 *, 4);
            sp30 = M2C_FIELD(&D_2142F4, s32 *, 8);
            M2C_FIELD(D_8007B0B4, s32 *, 0x24) = (s32) M2C_FIELD(&D_2142E8, s32 *, 0);
            M2C_FIELD(D_8007B0B4, s32 *, 0x28) = (s32) M2C_FIELD(&D_2142E8, s32 *, 4);
            M2C_FIELD(D_8007B0B4, s32 *, 0x2C) = (s32) M2C_FIELD(&D_2142E8, s32 *, 8);
            M2C_FIELD(D_8007B0B4, s32 *, 0) = (s32) M2C_FIELD(&D_2142E8, s32 *, 0);
            M2C_FIELD(D_8007B0B4, s32 *, 4) = (s32) M2C_FIELD(&D_2142E8, s32 *, 4);
            M2C_FIELD(D_8007B0B4, s32 *, 8) = (s32) M2C_FIELD(&D_2142E8, s32 *, 8);
            M2C_FIELD(D_8007B0B4, s32 *, 0x18) = (s32) M2C_FIELD(&D_2142F4, s32 *, 0);
            M2C_FIELD(D_8007B0B4, s32 *, 0x1C) = (s32) M2C_FIELD(&D_2142F4, s32 *, 4);
            M2C_FIELD(D_8007B0B4, s32 *, 0x20) = (s32) M2C_FIELD(&D_2142F4, s32 *, 8);
            func_8023B094(D_8007B0B4, D_8007B0B4, D_8007B0B4);
            M2C_FIELD(M2C_FIELD(D_8007B0B4, M2C_UNK **, 0x64), s16 *, 0xC) = 0;
            D_8006A4FC = D_8007B0B4;
            M2C_FIELD(M2C_FIELD(D_8007B0B4, M2C_UNK **, 0x64), s16 *, 0xE) = 0;
            temp_a1 = M2C_FIELD(D_8007B0B4, M2C_UNK **, 0x64);
            D_8007AFF8 = D_8007B0B0;
            M2C_FIELD(temp_a1, s16 *, 0x10) = 0;
            func_8023B094(D_8007B0B4, temp_a1);
            M2C_FIELD(D_8007B0B0, s16 *, 0xA6) = 0x8C;
            M2C_FIELD(D_8007B0B0, s16 *, 0x9A) = 2;
            if (M2C_FIELD(D_8007B0B4, s8 *, 0x71) != 8) {
                func_8027363C(M2C_FIELD(D_8007B0B4, s32 *, 0x88), 8);
            }
            goto block_8;
        }
        M2C_FIELD(M2C_FIELD(D_8007B0B0, M2C_UNK **, 0x10C), M2C_UNK **, 0x34) = &D_800312D0;
        M2C_FIELD(M2C_FIELD(D_8007B0B0, M2C_UNK **, 0x10C), s16 *, 4) = -1;
        M2C_FIELD(M2C_FIELD(D_8007B0B0, M2C_UNK **, 0x10C), s16 *, 2) = -1;
        M2C_FIELD(M2C_FIELD(D_8007B0B0, M2C_UNK **, 0x10C), s16 *, 0) = -1;
        func_8023DF7C(D_8007B0B4, M2C_FIELD(D_8007B0B0, M2C_UNK **, 0x10C), 0, 0xA, 0xA, 2);
        temp_v1_2 = M2C_FIELD(D_8007B0B0, M2C_UNK **, 0x10C);
        M2C_FIELD(D_8007B0B0, s16 *, 0x90) = 0;
        M2C_FIELD(temp_v1_2, u16 *, 0x1C) = (u16) (M2C_FIELD(temp_v1_2, u16 *, 0x1C) & 0xFFFD);
        temp_s4_2 = M2C_FIELD(arg0, M2C_UNK **, 8);
        M2C_FIELD(D_8007B0B4, s32 *, 0x24) = (s32) M2C_FIELD(temp_s4_2, s32 *, 0x24);
        M2C_FIELD(D_8007B0B4, s32 *, 0x28) = (s32) M2C_FIELD(temp_s4_2, s32 *, 0x28);
        M2C_FIELD(D_8007B0B4, s32 *, 0x2C) = (s32) M2C_FIELD(temp_s4_2, s32 *, 0x2C);
        M2C_FIELD(D_8007B0B4, s32 *, 0) = (s32) M2C_FIELD(temp_s4_2, s32 *, 0x24);
        M2C_FIELD(D_8007B0B4, s32 *, 4) = (s32) M2C_FIELD(temp_s4_2, s32 *, 0x28);
        M2C_FIELD(D_8007B0B4, s32 *, 8) = (s32) M2C_FIELD(temp_s4_2, s32 *, 0x2C);
        M2C_FIELD(D_8007B0B4, s32 *, 0x18) = (s32) M2C_FIELD(temp_s4_2, s32 *, 0x18);
        M2C_FIELD(D_8007B0B4, s32 *, 0x1C) = (s32) M2C_FIELD(temp_s4_2, s32 *, 0x1C);
        M2C_FIELD(D_8007B0B4, s32 *, 0x20) = (s32) M2C_FIELD(temp_s4_2, s32 *, 0x20);
        func_8023B094(D_8007B0B4, D_8007B0B4);
        D_8006A4FC = D_8007B0B4;
        D_8007AFF8 = D_8007B0B0;
        func_80273BCC();
        M2C_FIELD(M2C_FIELD(D_8007B0B4, M2C_UNK **, 0x64), s16 *, 0xC) = 0;
        M2C_FIELD(M2C_FIELD(D_8007B0B4, M2C_UNK **, 0x64), s16 *, 0xE) = 0;
        M2C_FIELD(M2C_FIELD(D_8007B0B4, M2C_UNK **, 0x64), s16 *, 0x10) = 0;
        func_8023B094(D_8007B0B4);
        M2C_FIELD(D_8007B0B0, s16 *, 0xA6) = 0x8C;
        M2C_FIELD(D_8007B0B0, s16 *, 0x9A) = 1;
block_8:
        M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 8), s16 *, 0x7A) = 0;
    }
}
