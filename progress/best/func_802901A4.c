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

s32 func_80113AD0();                     /* extern */
void func_8027003C(void);                            /* extern */
M2C_UNK func_8027006C(s32, s32);                    /* extern */
M2C_UNK func_80290320();                            /* extern */
extern void *D_8006A4FC;
extern void *D_8007AFF8;

typedef struct {
    char pad0[0x3B];
    s8 m3B;
    char pad3C[0x8];
    s32 m44;
    s32 m48;
    char pad4C[0x48];
    s16 m94;
    s16 m96;
    char pad98[0x2];
    s16 m9A;
    char pad9C[0x2];
    s16 m9E;
    char padA0[0x10];
    f32 mB0;
    f32 mB4;
    f32 mB8;
    f32 mBC;
    f32 mC0;
    f32 mC4;
    char padC8[0xC];
    f32 mD4;
} Rec_func_802901A4_D_8007AFF8;
typedef struct {
    char pad0[0x1C];
    f32 m1C;
    char pad20[0x4];
    f32 m24;
    f32 m28;
    f32 m2C;
} Rec_func_802901A4_D_8006A4FC;

void func_802901A4(void) {
    void *p8006A4FC;
    s32 temp_ret;
    s32 temp_ret_2;

    func_8027003C();
    (((Rec_func_802901A4_D_8007AFF8 *) D_8007AFF8)->m9A) = 1;
    (((Rec_func_802901A4_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_802901A4_D_8007AFF8 *) D_8007AFF8)->m44) | 4);
    p8006A4FC = D_8006A4FC;
    (((Rec_func_802901A4_D_8006A4FC *) p8006A4FC)->m28) = (f32) ((((Rec_func_802901A4_D_8006A4FC *) p8006A4FC)->m28) + *(f32 *)0x215644);
    p8006A4FC = D_8006A4FC;
    (((Rec_func_802901A4_D_8007AFF8 *) D_8007AFF8)->mB0) = (f32) (((Rec_func_802901A4_D_8006A4FC *) p8006A4FC)->m24);
    p8006A4FC = D_8006A4FC;
    (((Rec_func_802901A4_D_8007AFF8 *) D_8007AFF8)->mB4) = (f32) (((Rec_func_802901A4_D_8006A4FC *) p8006A4FC)->m28);
    do {
        (((Rec_func_802901A4_D_8007AFF8 *) D_8007AFF8)->m94) = 0xC8;
        p8006A4FC = D_8006A4FC;
        (((Rec_func_802901A4_D_8007AFF8 *) D_8007AFF8)->mB8) = (f32) (((Rec_func_802901A4_D_8006A4FC *) p8006A4FC)->m2C);
        (((Rec_func_802901A4_D_8007AFF8 *) D_8007AFF8)->mBC) = (f32) (((Rec_func_802901A4_D_8006A4FC *) D_8006A4FC)->m24);
    } while (0);
    (((Rec_func_802901A4_D_8007AFF8 *) D_8007AFF8)->mC0) = (f32) (((Rec_func_802901A4_D_8006A4FC *) D_8006A4FC)->m28);
    (((Rec_func_802901A4_D_8007AFF8 *) D_8007AFF8)->m9E) = 0xC8;
    (((Rec_func_802901A4_D_8007AFF8 *) D_8007AFF8)->mC4) = (f32) (((Rec_func_802901A4_D_8006A4FC *) D_8006A4FC)->m2C);
    temp_ret = func_80113AD0(D_8007AFF8);
    (((Rec_func_802901A4_D_8006A4FC *) D_8006A4FC)->m1C) = (f32) (temp_ret % 360);
    (((Rec_func_802901A4_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_802901A4_D_8007AFF8 *) D_8007AFF8)->m44) & ~2);
    (((Rec_func_802901A4_D_8007AFF8 *) D_8007AFF8)->m48) = (s32) ((((Rec_func_802901A4_D_8007AFF8 *) D_8007AFF8)->m48) & ~0x40);
    (((Rec_func_802901A4_D_8007AFF8 *) D_8007AFF8)->m96) = (s16) ((func_80113AD0() & 0xFF) + 0xFF);
    (((Rec_func_802901A4_D_8007AFF8 *) D_8007AFF8)->m3B) = 1;
    func_80290320();
    temp_ret_2 = func_80113AD0();
    (((Rec_func_802901A4_D_8007AFF8 *) D_8007AFF8)->mD4) = (f32) ((temp_ret_2 % 511) + 0x7F);
    func_8027006C(temp_ret_2 / 511, temp_ret_2 % 511);
}
