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

u32 func_80113AD0(void); /* matched callee */
s32 func_80271F88(s32, s32); /* matched callee */
void func_8028CD34(void); /* matched callee */
s32 func_8028D200(f32); /* matched callee */
extern u16 D_80036270;
extern s32 D_80036944;
extern void *D_8006A4FC;
extern void *D_8007AFF8;
extern u16 D_8007B240;
extern u8 D_8007B242;
extern u16 D_8007B244;

typedef struct {
    char pad0[0xC];
    s32 mC;
    char pad10[0x60];
    f32 m70;
    f32 m74;
    f32 m78;
    char pad7C[0x18];
    u16 m94;
    u16 m96;
    char pad98[0x2];
    u16 m9A;
    char pad9C[0x2];
    u16 m9E;
    u16 mA0;
    u16 mA2;
    char padA4[0x1C];
    f32 mC0;
} Rec_func_8028C94C_D_8007AFF8;
typedef struct {
    char pad0[0x4];
    f32 m4;
    f32 m8;
    f32 mC;
} Rec_func_8028C94C_temp_v0_3;
typedef struct {
    char pad0[0x24];
    f32 m24;
    char pad28[0x4];
    f32 m2C;
} Rec_func_8028C94C_D_8006A4FC;

void func_8028C94C(void) {
    s16 temp_a1;
    s16 var_v1;
    u16 temp_v0;
    u16 temp_v0_2;
    u16 temp_v0_4;
    u16 temp_v1;
    u16 temp_v1_2;
    void *temp_v0_3;

    temp_v0 = *(((((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->m9A) * 6) + &D_80036270);
    (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->m9E) = temp_v0;
    if ((s16) temp_v0 == -1) {
        (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->m9A) = 0U;
        (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->m9E) = (u16) D_80036270;
    }
    temp_v1 = (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->m9A);
    (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mA0) = (u16) M2C_FIELD(((temp_v1 * 6) + &D_80036270), u16 *, 2);
    temp_a1 = (s16) (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->m9E);
    (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->m9A) = (u16) ((((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->m9A) + 1);
    (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mA2) = (u16) M2C_FIELD(((temp_v1 * 6) + &D_80036270), u16 *, 4);
    switch (temp_a1) {
    case 0:
        if ((((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mC0) != 0.0f) {
            (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mA0) = 0x61U;
        }
        var_v1 = (s16) (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mA0);
        if (var_v1 == 0x61) {
            (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mA0) = (u16) D_8007B240;
            var_v1 = (s16) (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mA0);
        }
        if (var_v1 == 0x60) {
            (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mA0) = (u16) D_8007B244;
        }
        if ((s16) (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mA0) == 0x62) {
            temp_v0_2 = func_80113AD0() % 3;
            (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mA0) = temp_v0_2;
            if ((s16) temp_v0_2 >= 3) {
                (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mA0) = 0U;
            }
        }
        (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->m96) = (u16) (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mA0);
        temp_v0_3 = (*(s32 *)((((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mC) + ((s16) (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mA0) * 2) + ((((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->m94) * 8)) * 0x34) + D_80036944;
        (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->m70) = (f32) (((Rec_func_8028C94C_temp_v0_3 *) temp_v0_3)->m4);
        (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->m74) = (f32) (((Rec_func_8028C94C_temp_v0_3 *) temp_v0_3)->m8);
        (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->m78) = (f32) (((Rec_func_8028C94C_temp_v0_3 *) temp_v0_3)->mC);
        if (((s16) (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mA0) == D_8007B240) && ((((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->m96) == D_8007B244)) {
            if ((func_8028D200(*(f32 *)0x2153D8) & 0xFF) != 1) {
                return;
            }
block_30:
            (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->m9E) = -1U;
            return;
        }
    default:
        return;
    case 5:
        if ((((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mC0) != 0.0f) {
            (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->m9E) = -1U;
        }
        /* fallthrough */
    case 1:
    case 2:
    case 3:
        func_8028CD34();
        return;
    case 4:
        if ((((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mC0) != 0.0f) {
            (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mA0) = 0x63U;
        }
        if ((s16) (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mA0) == 0x63) {
            (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mA0) = (u16) D_8007B242;
        }
        if ((s16) (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mA0) == 0x62) {
            temp_v0_4 = func_80113AD0() % 3;
            (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mA0) = temp_v0_4;
            if ((s16) temp_v0_4 >= 3) {
                (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mA0) = 0U;
            }
        }
        func_8028CD34();
        temp_v1_2 = (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mA0);
        (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->m94) = temp_v1_2;
        (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->m70) = (f32) (((Rec_func_8028C94C_D_8006A4FC *) D_8006A4FC)->m24);
        (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->m78) = (f32) (((Rec_func_8028C94C_D_8006A4FC *) D_8006A4FC)->m2C);
        (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->m74) = (f32) M2C_FIELD((((s16) *(s32 *)((((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mC) + ((((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->m96) * 2) + ((temp_v1_2 & 0xFFFF) * 8)) * 0x34) + D_80036944), f32 *, 8);
        if ((s16) (((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->mA0) == D_8007B242) {
            if (((((Rec_func_8028C94C_D_8007AFF8 *) D_8007AFF8)->m94) == D_8007B242) && ((func_8028D200(*(f32 *)0x2153DC) & 0xFF) == 1)) {
                goto block_30;
            }
            goto block_32;
        }
block_32:
        func_80271F88(5, 0x64);
        break;
    }
}
