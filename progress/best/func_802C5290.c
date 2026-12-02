/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (((struct { __typeof__(*(type_ptr)0) v; } *)((s8 *)(expr) + (offset)))->v)
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_80239A3C(f32);                         /* extern */
M2C_UNK func_8023DF7C(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK func_802C0C58(M2C_UNK);                     /* extern */
s32 func_802C54E4();                                /* extern */
extern M2C_UNK D_8002D390;
extern s32 D_8002D420;
extern M2C_UNK D_8002DBD0;
extern M2C_UNK D_80075518;
extern M2C_UNK D_80075568;

typedef struct {
    char pad0[0xC];
    f32 mC;
    f32 m10;
    f32 m14;
    char pad18[0x4];
    f32 m1C;
} Rec_func_802C5290_var_s0;

void func_802C5290(void) {
char *__repair_addr;

    M2C_UNK *__base_D_8002DBD0;
    f32 sp18;
    f32 sp1C_1;
    f32 sp1C_2;
    f32 sp20_1;
    f32 sp20_2;
    f32 sp28_1;
    f32 sp28_2;
    f32 sp2C_1;
    f32 sp2C_2;
    f32 sp30_1;
    f32 sp30_2;
    M2C_UNK *var_s0;
    f32 temp_ft1f;
    f32 temp_ft2;
    f32 temp_ft2_2;
    f32 temp_ft2f;

    __base_D_8002DBD0 = &D_8002DBD0;
    if (M2C_FIELD(__base_D_8002DBD0, s32 *, 8) == 0) {
        var_s0 = &D_80075568;
        if (M2C_FIELD(__base_D_8002DBD0, s32 *, 0x18) == 0) {
            if (D_8002D420 & 0x80) {
                goto block_3;
            }
            if (func_802C54E4() != 0) {
                sp18 = 0.0f;
                sp1C_1 = *(f32 *)0x218490;
                sp20_1 = *(f32 *)0x218494;
__repair_addr = (char *)(((M2C_UNK *) ((u8 *) &D_80075518 + 0x50)));

                func_80239A3C(M2C_FIELD(__repair_addr, f32 *, 0x1C));
                temp_ft1f = M2C_FIELD(&sp18, f32 *, 4);
                temp_ft2 = M2C_FIELD(&sp18, f32 *, 8);
                sp28_1 = (sp18 * M2C_FIELD(&D_8002D390, f32 *, 0)) + (temp_ft1f * M2C_FIELD(&D_8002D390, f32 *, 4)) + (temp_ft2 * M2C_FIELD(&D_8002D390, f32 *, 8));
                sp2C_1 = (sp18 * M2C_FIELD(&D_8002D390, f32 *, 0xC)) + (temp_ft1f * M2C_FIELD(&D_8002D390, f32 *, 0x10)) + (temp_ft2 * M2C_FIELD(&D_8002D390, f32 *, 0x14));
                sp30_1 = (sp18 * M2C_FIELD(&D_8002D390, f32 *, 0x18)) + (temp_ft1f * M2C_FIELD(&D_8002D390, f32 *, 0x1C)) + (temp_ft2 * M2C_FIELD(&D_8002D390, f32 *, 0x20));
                M2C_FIELD(((M2C_UNK *) ((u8 *) &D_80075518 + 0x50)), f32 *, 0xC) = sp28_1;
                M2C_FIELD(((M2C_UNK *) ((u8 *) &D_80075518 + 0x50)), f32 *, 0x10) = sp2C_1;
                M2C_FIELD(((M2C_UNK *) ((u8 *) &D_80075518 + 0x50)), f32 *, 0x14) = sp30_1;
                func_8023DF7C(&D_80075568, &D_80075518, 0x12, 0xA, 0x14, 2);
                func_802C0C58(1);
            }
            return;
        }
        goto block_4;
    }
block_3:
    var_s0 = &D_80075568;
block_4:
    sp18 = 0.0f;
    sp1C_2 = *(f32 *)0x218488;
    sp20_2 = *(f32 *)0x21848C;
    do { func_80239A3C((((Rec_func_802C5290_var_s0 *) var_s0)->m1C)); } while (0);
    temp_ft2_2 = M2C_FIELD(&sp18, f32 *, 4);
    temp_ft2f = M2C_FIELD(&sp18, f32 *, 8);
    sp28_2 = (sp18 * M2C_FIELD(&D_8002D390, f32 *, 0)) + (temp_ft2_2 * M2C_FIELD(&D_8002D390, f32 *, 4)) + (temp_ft2f * M2C_FIELD(&D_8002D390, f32 *, 8));
    sp2C_2 = (sp18 * M2C_FIELD(&D_8002D390, f32 *, 0xC)) + (temp_ft2_2 * M2C_FIELD(&D_8002D390, f32 *, 0x10)) + (temp_ft2f * M2C_FIELD(&D_8002D390, f32 *, 0x14));
    sp30_2 = (sp18 * M2C_FIELD(&D_8002D390, f32 *, 0x18)) + (temp_ft2_2 * M2C_FIELD(&D_8002D390, f32 *, 0x1C)) + (temp_ft2f * M2C_FIELD(&D_8002D390, f32 *, 0x20));
    (((Rec_func_802C5290_var_s0 *) var_s0)->mC) = sp28_2;
    (((Rec_func_802C5290_var_s0 *) var_s0)->m10) = sp2C_2;
    (((Rec_func_802C5290_var_s0 *) var_s0)->m14) = sp30_2;
    func_8023DF7C(var_s0, &D_80075518, 0x12, 0xA, 0x28, 2);
    func_802C0C58(1);
    M2C_FIELD(&D_80075518, s16 *, 0x22) = 0x40;
}
