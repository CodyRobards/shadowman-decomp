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

M2C_UNK func_8011BA20(f32 *, M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK func_802244AC(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_802383C0(M2C_UNK *);                   /* extern */
M2C_UNK func_802397D0(s32);                         /* extern */
M2C_UNK func_8023981C(s32);                         /* extern */
M2C_UNK func_802398C8(f32 *, f32 *, f32 *);         /* extern */
M2C_UNK func_80239AEC(s32 *, f32 *);                /* extern */
M2C_UNK func_8026CB44(M2C_UNK *, s32);              /* extern */
M2C_UNK func_8026CB74(M2C_UNK *, s32, s32, s32, f32); /* extern */
s32 func_80296738(M2C_UNK);                         /* extern */
s32 func_802968C0(s32, f32);                        /* extern */
extern s32 D_8002C1B0;
extern s32 D_8005EA2C;
extern s32 D_80075558;

void func_8026C95C(s32 arg0, s32 arg1, M2C_UNK arg2, s32 arg3, s32 arg4, void *arg5, void *arg6, s32 arg7, s32 arg9, s32 arg10, f32 arg11) {
    M2C_UNK sp18;
    s32 sp30;
    s32 sp34;
    s32 sp38;
    M2C_UNK32 sp3C;
    M2C_UNK32 sp40;
    M2C_UNK32 sp44;
    f32 sp48;
    f32 sp4C;
    M2C_UNK32 sp70;
    M2C_UNK32 sp74;
    M2C_UNK32 sp78;
    s32 sp7C;
    s32 sp80;
    s32 sp84;
    s8 sp88;
    s32 sp98;
    f32 spA8;
    f32 spD8;
    f32 spE8;
    f32 spF8;
    f32 *temp_a0;
    f64 var_f4;

    func_8011BA20(&spD8, 0, 0x30);
    sp30 = M2C_FIELD(arg5, s32 *, 0);
    sp34 = M2C_FIELD(arg5, s32 *, 4);
    sp38 = M2C_FIELD(arg5, s32 *, 8);
    sp3C = 0;
    sp40 = 0;
    sp44 = 0;
    sp80 = 0;
    sp84 = 0;
    sp48 = *(f32 *)0x20E490;
    sp88 = (s8) arg7;
    var_f4 = (f64) arg1;
    sp98 = func_80296738(arg2);
    if (arg1 < 0) {
        var_f4 += *(f64 *)0x20E498;
    }
    sp7C = func_802968C0(arg0, (f32) var_f4);
    func_8026CB74(&sp18, arg7 & 0xFF, arg9, arg10, arg11);
    func_8026CB44(&sp18, arg3 & 0xFFFF);
    spD8 = M2C_FIELD(arg6, f32 *, 0);
    spE8 = M2C_FIELD(arg6, f32 *, 4);
    spF8 = M2C_FIELD(arg6, f32 *, 8);
    func_802397D0(D_8005EA2C + 0x3C);
    func_80239AEC(&sp30, &sp4C);
    sp70 = sp3C;
    sp74 = sp40;
    sp78 = sp44;
    func_802398C8(D_80075558 + (arg4 << 6), &sp4C, &spA8);
    func_802398C8(&spA8, &spD8, &spA8);
    temp_a0 = D_8005EA2C + 0x3C;
    func_802398C8(temp_a0, &spA8, temp_a0);
    func_802383C0(&sp18);
    D_8002C1B0 = sp98;
    func_802244AC(&sp18, 1);
    func_8023981C(D_8005EA2C + 0x3C);
}
