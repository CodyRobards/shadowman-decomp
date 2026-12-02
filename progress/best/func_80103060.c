/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK __osGetSR();                                /* extern */
M2C_UNK func_801034E0(s32);                         /* extern */
M2C_UNK func_801069C0(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_80116920(s32 *);            /* extern */
extern M2C_UNK D_103298;
extern M2C_UNK D_34280;
extern M2C_UNK D_4A440;
extern s32 D_8000030C;
extern M2C_UNK D_8000031C;
extern s8 D_8004DF48;
extern M2C_UNK D_103298;
extern s32 D_80075B10;
extern M2C_UNK D_8007DB78;

void func_80103060(M2C_UNK *arg1) {
    M2C_UNK *hoist_D_8000031C;
    u8 *base;
    M2C_UNK *var_a1;
    s32 var_a0;
    s32 var_a0_2;
    u32 var_v1;

    var_a0 = (s32) &D_4A440 | 0x80000000;
    if (&D_34280 != NULL) {
      var_v1 = 0;
        var_a1 = &D_34280;
        do {
            *(s32 *)var_a0 = 0;
            var_v1 += 4;
            var_a0 += 4;
        } while (var_v1 < (u32) &D_34280);
    } else {
        var_a1 = arg1;
    }
    func_80116920((s32 *) var_a0);
    __osGetSR();
    base = (u8 *)&D_8007DB78;
    *(s32 *)(base + 0x90) = 0;
    { u8 *__fence_base; do { __fence_base = base; } while (0); __fence_base[0x8E] = 0; }
    if (D_8000030C == 1) {
        hoist_D_8000031C = &D_8000031C;
        var_a0_2 = M2C_FIELD(hoist_D_8000031C, s32 *, 0);
        if (var_a0_2 == 0x0C0DFACE) {
            M2C_FIELD(hoist_D_8000031C, s16 *, 4) = 0;
        } else {
            goto block_7;
        }
    } else {
block_7:
        var_a0_2 = 0x0C0DFACE;
        M2C_FIELD(hoist_D_8000031C, s16 *, 4) = 0;
        M2C_FIELD(hoist_D_8000031C, s16 *, 6) = 0;
        { M2C_UNK *__fence_hoist_D_8000031C; do { __fence_hoist_D_8000031C = hoist_D_8000031C; } while (0); M2C_FIELD(__fence_hoist_D_8000031C, s32 *, 0) = 0x0C0DFACE; }
        M2C_FIELD(hoist_D_8000031C, s16 *, 8) = 0x1E;
        M2C_FIELD(hoist_D_8000031C, s8 *, 0xA) = 0;
    }
    D_80075B10 = 0xFF;
    base[10] = 0;
    base[12] = 0;
    base[13] = 1;
    D_8004DF48 = 0;
    func_801034E0(var_a0_2);
    func_801069C0(&D_103298, 0x80, 0, 0);
}
