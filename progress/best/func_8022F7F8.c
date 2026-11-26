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

M2C_UNK func_80104980(s16, s32, s32, M2C_UNK *);    /* extern */
s32 func_80104BC0(s32, s16);                        /* extern */
M2C_UNK func_8022F7D0(void *, s32);                 /* extern */
s32 func_8022FCBC(s32, u16);                        /* extern */
M2C_UNK func_80230048(M2C_UNK, s32);                /* extern */
extern M2C_UNK D_8004AE18;
extern s32 D_80052764;
extern s32 D_8005987C;

void func_8022F7F8(void *arg0) {
    s32 temp_v0;
    s32 temp_v0_2;

    if (!(M2C_FIELD(arg0, u16 *, 6) & 2)) {
        temp_v0 = func_80104BC0(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s16 *, 4));
        temp_v0_2 = func_8022FCBC(temp_v0, M2C_FIELD(arg0, u16 *, 0x18));
        if (temp_v0_2 == 0) {
            D_8005987C = temp_v0;
            return;
        }
        func_80104980(M2C_FIELD(arg0, s16 *, 4), temp_v0_2, M2C_FIELD(arg0, s32 *, 0), &D_8004AE18);
        func_80230048(0, temp_v0_2);
        M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 2);
        M2C_FIELD(arg0, s32 *, 0x1C) = (s32) D_80052764;
        func_8022F7D0(arg0, temp_v0_2);
    }
}
