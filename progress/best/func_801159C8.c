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

void *func_801158E0();                              /* extern */
s32 func_80115B00(M2C_UNK);                         /* extern */
s32 func_80115B20(M2C_UNK, M2C_UNK, void *, s32);   /* extern */
s32 func_80115C20(s32);                             /* extern */
M2C_UNK func_80115C50(M2C_UNK);                     /* extern */
M2C_UNK func_80118630(void *, M2C_UNK);             /* extern */
extern M2C_UNK D_A0000000;

void func_801159C8(void *arg0) {
    void *temp_v0;

    temp_v0 = func_801158E0();
    if (M2C_FIELD(temp_v0, s32 *, 4) & 1) {
        M2C_FIELD(temp_v0, s32 *, 0x18) = (s32) M2C_FIELD(temp_v0, s32 *, 0x38);
        M2C_FIELD(temp_v0, s32 *, 0x1C) = (s32) M2C_FIELD(temp_v0, s32 *, 0x3C);
        M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) & ~1);
        if (M2C_FIELD(temp_v0, s32 *, 4) & 4) {
            M2C_FIELD(temp_v0, s32 *, 0x10) = (s32) *(s32 *)((M2C_FIELD(arg0, s32 *, 0x38) + 0xBFC) | (s32) &D_A0000000);
        }
    }
    func_80118630(temp_v0, 0x40);
    func_80115C50(0x2B00);
    do {

    } while (func_80115C20(0x04001000) == -1);
    do {

    } while (func_80115B20(1, 0x04000FC0, temp_v0, 0x40) == -1);
    do {

    } while (func_80115B00(1) != 0);
    do {

    } while (func_80115B20(1, 0x04001000, M2C_FIELD(temp_v0, M2C_UNK **, 8), M2C_FIELD(temp_v0, s32 *, 0xC)) == -1);
}
