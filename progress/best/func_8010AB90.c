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

M2C_UNK alLink(void *, M2C_UNK *);                  /* extern */
M2C_UNK func_801069C0(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 *func_8010EED0(M2C_UNK, M2C_UNK, s32, M2C_UNK, s32); /* extern */
M2C_UNK func_8010EFB0(M2C_UNK *, void *);           /* extern */
s32 func_80113D80(s32);                             /* extern */
M2C_UNK func_80116EB0(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK osCreateMesgQueue(M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
extern M2C_UNK D_10AF18;
extern M2C_UNK D_10B31C;
extern M2C_UNK D_80046560;
extern M2C_UNK D_80046630;
extern M2C_UNK D_80049970;
extern s32 D_8004E060;
extern s32 D_8004E064;
extern s32 *D_8004E070;
extern M2C_UNK D_8004E0CC;
extern s8 D_8004E120;
extern M2C_UNK D_8004E130;
extern M2C_UNK D_8004E5E0;
extern M2C_UNK D_8004E608;
extern M2C_UNK D_8004E630;
extern M2C_UNK D_8004EAF8;
extern M2C_UNK D_8004EB10;
extern M2C_UNK D_8004EB28;

void func_8010AB90(void *arg0, void *arg2) {
    M2C_UNK *var_s0;
    f32 temp_f4;
    f64 var_f4;
    s32 **var_s0_2;
    s32 **var_s0_3;
    s32 *temp_v0_3;
    s32 temp_f2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s2_3;
    void *var_s1;

    D_8004E120 = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &D_10B31C;
    temp_v0 = func_80113D80(M2C_FIELD(arg2, s32 *, 0));
    M2C_FIELD(arg0, s32 *, 0x18) = temp_v0;
    temp_v0_2 = M2C_FIELD(arg2, s32 *, 4);
    var_f4 = (f64) temp_v0_2;
    if (temp_v0_2 < 0) {
        var_f4 += *(f64 *)0x100790;
    }
    temp_f4 = (f32) var_f4 * (f32) temp_v0 * *(f32 *)0x100798;
    temp_f2 = (s32) temp_f4;
    D_8004E060 = temp_f2;
    if ((f32) temp_f2 < temp_f4) {
        D_8004E060 = temp_f2 + 1;
    }
    if (D_8004E060 & 0xF) {
        D_8004E060 = (D_8004E060 & ~0xF) + 0x10;
    }
    func_8010EFB0(&D_8004E0CC, arg0);
    var_s2 = 0;
    var_s0 = &D_8004E130;
    var_s1 = &D_8004E130 + 0x14;
    M2C_FIELD(&D_8004E130, s32 *, 4) = 0;
    M2C_FIELD(&D_8004E130, s32 *, 0) = 0;
    do {
        alLink(var_s1, var_s0);
        var_s1 += 0x14;
        var_s2 += 1;
        M2C_FIELD(var_s0, s32 **, 0x10) = func_8010EED0(0, 0, M2C_FIELD(arg0, s32 *, 0x14), 1, 0x300);
        var_s0 += 5;
    } while (var_s2 < 0x3B);
    var_s2_2 = 0;
    var_s0_2 = &D_8004E070;
    M2C_FIELD(((var_s2 * 0x14) + &D_8004E130), s32 **, 0x10) = func_8010EED0(0, 0, M2C_FIELD(arg0, s32 *, 0x14), 1, 0x300);
    do {
        var_s2_2 += 1;
        *var_s0_2 = func_8010EED0(0, 0, M2C_FIELD(arg0, s32 *, 0x14), 1, M2C_FIELD(arg2, s32 *, 8) * 8);
        var_s0_2 += 4;
    } while (var_s2_2 < 2);
    var_s2_3 = 0;
    var_s0_3 = &D_8004E070;
    D_8004E064 = M2C_FIELD(arg2, s32 *, 8);
    do {
        M2C_FIELD(var_s0_3, s32 **, 8) = func_8010EED0(0, 0, M2C_FIELD(arg0, s32 *, 0x14), 1, D_8004E060 * 4);
        M2C_FIELD(var_s0_3, M2C_UNK **, 0x18) = &D_8004EB10;
        M2C_FIELD(var_s0_3, s32 *, 0x14) = 0;
        temp_v0_3 = func_8010EED0(0, 0, M2C_FIELD(arg0, s32 *, 0x14), 1, 0x40);
        M2C_FIELD(var_s0_3, s32 **, 0x10) = temp_v0_3;
        *temp_v0_3 = 2;
        M2C_FIELD(M2C_FIELD(var_s0_3, s32 **, 0x10), M2C_UNK **, 8) = &D_80046560;
        M2C_FIELD(M2C_FIELD(var_s0_3, s32 **, 0x10), s32 *, 0xC) = (s32) (&D_80046630 - (s32) &D_80046560);
        M2C_FIELD(M2C_FIELD(var_s0_3, s32 **, 0x10), s32 *, 4) = 0;
        M2C_FIELD(M2C_FIELD(var_s0_3, s32 **, 0x10), M2C_UNK **, 0x10) = &D_80046630;
        M2C_FIELD(M2C_FIELD(var_s0_3, s32 **, 0x10), s32 *, 0x14) = 0x1000;
        M2C_FIELD(M2C_FIELD(var_s0_3, s32 **, 0x10), M2C_UNK **, 0x18) = &D_80049970;
        M2C_FIELD(M2C_FIELD(var_s0_3, s32 **, 0x10), s32 *, 0x1C) = 0x800;
        M2C_FIELD(M2C_FIELD(var_s0_3, s32 **, 0x10), s32 *, 0x38) = 0;
        M2C_FIELD(M2C_FIELD(var_s0_3, s32 **, 0x10), s32 *, 0x3C) = 0;
        M2C_FIELD(M2C_FIELD(var_s0_3, s32 **, 0x10), s32 *, 0x20) = 0;
        M2C_FIELD(M2C_FIELD(var_s0_3, s32 **, 0x10), s32 *, 0x24) = 0;
        var_s2_3 += 1;
        M2C_FIELD(M2C_FIELD(var_s0_3, s32 **, 0x10), s32 *, 0x28) = 0;
        M2C_FIELD(M2C_FIELD(var_s0_3, s32 **, 0x10), s32 *, 0x2C) = 0;
        var_s0_3 += 0x1C;
    } while (var_s2_3 < 3);
    osCreateMesgQueue(&D_8004EAF8, &D_8004E5E0, 0xA);
    osCreateMesgQueue(&D_8004EB10, &D_8004E608, 0xA);
    osCreateMesgQueue(&D_8004E630, &D_8004EB28, 0x3C);
    func_801069C0(&D_10AF18, 0x200, 0x7A, 0xA);
    func_80116EB0(&D_8004EAF8, 4, 1);
}
