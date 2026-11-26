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

M2C_UNK func_80238548(void *);                      /* extern */
M2C_UNK func_80238C28();                            /* extern */
M2C_UNK func_80239864(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK func_80239C38(void *, M2C_UNK *);           /* extern */
M2C_UNK func_8023A154(f32, f32, f32 *, f32, M2C_UNK *, M2C_UNK *); /* extern */
extern f32 D_8002D2C8;
extern f32 D_8002D2CC;
extern f32 D_8002D2D0;
extern M2C_UNK D_8002D330;
extern M2C_UNK D_8005E9E4;
extern M2C_UNK D_80069730;
extern M2C_UNK D_80069848;
extern M2C_UNK D_80069878;
extern M2C_UNK D_80069880;
extern f32 D_8006988C;
extern M2C_UNK D_80069890;
extern f32 D_80069898;
extern s32 D_8006989C;
extern M2C_UNK D_80075568;

void func_802383C0(void *arg0) {
    M2C_UNK *var_v0;

    if ((M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0x64), s32 *, 0x3C) & 0x7F) == 1) {
        func_80238C28();
        return;
    }
    if (arg0 != &D_80075568) {
        func_80239C38(arg0 + 0x18, &D_80069848);
        var_v0 = (M2C_UNK *)0x80070000;
    } else {
        func_80239864(&D_8002D330, &D_80069848);
        var_v0 = &D_80069848;
    }
    func_8023A154(-D_8002D2C8, -D_8002D2CC, &D_8002D2D0, -D_8002D2D0, &D_80069880, var_v0);
    if (M2C_FIELD(arg0, u16 *, 0x7E) & 8) {
        D_80069898 = (f32) M2C_FIELD(&D_8005E9E4, u8 *, 0);
        M2C_FIELD(&D_80069890, f32 *, 4) = (f32) M2C_FIELD(&D_8005E9E4, u8 *, 1);
        M2C_FIELD(&D_80069890, f32 *, 0) = (f32) M2C_FIELD(&D_8005E9E4, u8 *, 2);
    } else {
        D_80069898 = 0.0f;
        M2C_FIELD(&D_80069890, f32 *, 4) = 0.0f;
        M2C_FIELD(&D_80069890, f32 *, 0) = 0.0f;
    }
    D_8006989C = 0;
    D_8006988C = (f32) M2C_FIELD(&D_80069730, u8 *, 0);
    M2C_FIELD(&D_80069878, f32 *, 4) = (f32) M2C_FIELD(&D_80069730, u8 *, 1);
    M2C_FIELD(&D_80069878, f32 *, 0) = (f32) M2C_FIELD(&D_80069730, u8 *, 2);
    if (M2C_FIELD(arg0, u16 *, 0x7E) & 4) {
        func_80238548(arg0);
    }
}
