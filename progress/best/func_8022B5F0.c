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

M2C_UNK func_80105B78(M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_80105BEC(M2C_UNK *);                   /* extern */
M2C_UNK func_80116D80(M2C_UNK *, M2C_UNK **, M2C_UNK); /* extern */
M2C_UNK func_80116EB0(M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_8022B090();                            /* extern */
M2C_UNK osCreateMesgQueue(M2C_UNK *, void *, M2C_UNK); /* extern */
extern M2C_UNK D_8002D1C0;
extern M2C_UNK D_8002D1D0;
extern M2C_UNK D_8002D1E0;
extern s32 D_800458F0;
extern M2C_UNK D_8005901C;
extern M2C_UNK D_80059738;
extern M2C_UNK D_80075518;
extern M2C_UNK D_8007DB78;

void func_8022B5F0(void) {
    M2C_UNK sp10;
    M2C_UNK sp20;
    void *sp30;
    M2C_UNK (*temp_v0_2)(void *);
    M2C_UNK *temp_a0;
    s32 temp_v0;
    s32 temp_v1;

    osCreateMesgQueue(&D_80059738, &D_80059738 + 0x18, 5);
    M2C_FIELD(&D_80059738, u8 *, 0x2D) = 0U;
    M2C_FIELD(&D_80059738, u8 *, 0x2C) = 0U;
    func_80105B78(&sp20, &D_80059738, 2);
loop_1:
loop_2:
    func_80116D80(&D_80059738, &sp30, 1);
    if (sp30 == (void *)2) {
        if ((M2C_FIELD(&D_8007DB78, u8 *, 5) == 0) || (D_800458F0 != 0) || (M2C_FIELD(&D_80075518, u16 *, 0x1C) & 4)) {
            func_8022B090();
        }
        if (((s32 (*)()) *(s32 *)((M2C_FIELD(&D_80059738, s32 *, 0x34) * 4) + &D_8002D1E0))() != 0) {
            M2C_FIELD(&D_80059738, s8 *, 0x2E) = 0;
            func_80116EB0(&D_8005901C, &D_8002D1C0, 0);
            func_80105BEC(&sp10);
            M2C_FIELD(&D_80059738, u8 *, 0x2C) = 0U;
        }
        goto loop_2;
    }
    if (sp30 == (void *)3) {
        func_80116EB0(&D_8005901C, &D_8002D1C0, 0);
loop_11:
        func_80116D80(&D_80059738, &sp30, 1);
        goto loop_11;
    }
    temp_v1 = M2C_FIELD(sp30, s32 *, 0);
    if (temp_v1 == 1) {
        M2C_FIELD(&D_80059738, u8 *, 0x2D) = 0U;
    } else if (temp_v1 == 0) {
        M2C_FIELD(&D_80059738, u8 *, 0x2D) = 1U;
    } else if (temp_v1 != 2) {
        if (temp_v1 != 3) {

        } else {
            if (M2C_FIELD(&D_80059738, u8 *, 0x2C) != 0) {
                func_80105BEC(&sp10);
                M2C_FIELD(&D_80059738, u8 *, 0x2C) = 0U;
            }
            M2C_FIELD(&D_80059738, s8 *, 0x2E) = 0;
            func_80116EB0(&D_8005901C, &D_8002D1C0, 1);
        }
    } else if (M2C_FIELD(&D_80059738, u8 *, 0x2D) != 0) {
        temp_v0 = M2C_FIELD(sp30, s32 *, 8);
        M2C_FIELD(&D_80059738, s32 *, 0x34) = temp_v0;
        temp_v0_2 = *(s32 *)((temp_v0 * 4) + &D_8002D1D0);
        if (temp_v0_2 != NULL) {
            temp_v0_2(sp30);
        }
        if (M2C_FIELD(&D_80059738, u8 *, 0x2C) == 0) {
            func_80105B78(&sp10, &D_80059738, 1);
            M2C_FIELD(&D_80059738, u8 *, 0x2C) = 1U;
        }
    }
    temp_a0 = M2C_FIELD(sp30, M2C_UNK **, 4);
    if (temp_a0 != NULL) {
        func_80116EB0(temp_a0, NULL, 0);
        goto loop_2;
    }
    goto loop_1;
}
