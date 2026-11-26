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

M2C_UNK func_8023A154(M2C_UNK32, M2C_UNK32, s32, M2C_UNK *, void *); /* extern */
M2C_UNK func_8023DF7C(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
extern s32 D_8002D420;
extern M2C_UNK D_80044EB0;
extern s32 D_800458AC;
extern M2C_UNK D_80075518;
extern M2C_UNK D_80075568;

void func_802C413C(void) {
    M2C_UNK sp18;
    f32 sp20;
    f32 temp_fv0f;
    f32 temp_fv0f_2;

    if ((D_8002D420 & 0x80) && (D_800458AC == 0) && (M2C_FIELD(&D_80044EB0, s16 *, 0x16) != 0) && (M2C_FIELD(&D_80044EB0, s32 *, 0) != 0)) {
        M2C_FIELD(M2C_FIELD(&D_80075518, M2C_UNK **, 0x30), s32 *, 0x410) = 0;
        M2C_FIELD(M2C_FIELD(&D_80075518, M2C_UNK **, 0x30), s32 *, 0x40C) = 0;
        func_8023A154(M2C_FIELD(&D_80075568, M2C_UNK32 *, 0xC), M2C_FIELD(&D_80075568, M2C_UNK32 *, 0x10), M2C_FIELD(&D_80075568, s32 *, 0x14), &sp18, &D_80075568 + 0x34);
        D_800458AC = 1;
        if (D_8002D420 & 1) {
            temp_fv0f = *(f32 *)0x218430;
            M2C_FIELD(&D_80075568, M2C_UNK32 *, 0xC) = 0;
            M2C_FIELD(&D_80075568, M2C_UNK32 *, 0x10) = 0;
            M2C_FIELD(&D_80075568, s32 *, 0x14) = 0;
            if (temp_fv0f < sp20) {
                sp20 = temp_fv0f;
            }
            M2C_FIELD(M2C_FIELD(&D_80075518, M2C_UNK **, 0x30), f32 *, 0x3A0) = sp20;
            func_8023DF7C(&D_80075568, &D_80075518, 0x22, 0xA, 0xA, 2);
            M2C_FIELD(&D_80044EB0, f32 *, 0x380) = *(f32 *)(f32 *)0x218434;
            return;
        }
        if (D_8002D420 & 2) {
            temp_fv0f_2 = *(f32 *)0x218438;
            if (sp20 < temp_fv0f_2) {
                sp20 = temp_fv0f_2;
            }
            M2C_FIELD(M2C_FIELD(&D_80075518, M2C_UNK **, 0x30), f32 *, 0x1600) = *(f32 *)(f32 *)0x21843C;
            func_8023DF7C(&D_80075568, &D_80075518, 0x65, 0xA, 0xA, 2);
            M2C_FIELD(&D_80044EB0, f32 *, 0x380) = *(f32 *)(f32 *)0x218440;
            return;
        }
        M2C_FIELD(M2C_FIELD(&D_80075518, M2C_UNK **, 0x30), f32 *, 0x3A0) = 0.0f;
        func_8023DF7C(&D_80075568, &D_80075518, 0xF, 0xA, 0x14, 2);
        M2C_FIELD(&D_80044EB0, f32 *, 0x380) = *(f32 *)(f32 *)0x218444;
    }
}
