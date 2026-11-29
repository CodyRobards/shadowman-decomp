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
extern int D_80052774;
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O1 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

extern s32 D_80052770;
extern s32 D_80075518;
extern void *D_8007555C;
extern s32 D_8007BDF0;
extern s32 D_8007BE2C;

typedef struct {
    char pad0[0x2C];
    f32 m2C;
} Rec_func_802BCA28_temp_v0;
typedef struct {
    char pad0[0x2C];
    f32 m2C;
} Rec_func_802BCA28_temp_v0_2;
typedef struct {
    char pad0[0x2C];
    f32 m2C;
} Rec_func_802BCA28_temp_v0_3;
typedef struct {
    char pad0[0x20];
    s32 m20;
    s32 m24;
    s32 m28;
} Rec_func_802BCA28_temp_v0_4;
typedef struct {
    char pad0[0x110];
    s32 m110;
    s32 m114;
    s32 m118;
} Rec_func_802BCA28_D_8007555C;

void func_802BCA28(void) {
    void *p8007555C;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    s32 var_v1;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;

    if ((D_8007BDF0 == 0) || (D_8007BDF0 != D_8007BE2C)) {
        temp_v0 = *(s32 *)(s32 * *)(D_80075518 + 0x44) + 0xC0;
        temp_fv0f = (*((f32 *) (((char *) temp_v0) + 0x2C)));
        if (temp_fv0f != 0.0f) {
            (*((f32 *) (((char *) temp_v0) + 0x2C))) = (f32) (temp_fv0f - (temp_fv0f * *(f32 *)0x218074));
            temp_v0_2 = *(s32 *)(s32 * *)(D_80075518 + 0x44) + 0xC0;
            if (fabsf((((Rec_func_802BCA28_temp_v0_2 *) temp_v0_2)->m2C)) < *(f32 *)0x218078) {
                (((Rec_func_802BCA28_temp_v0_2 *) temp_v0_2)->m2C) = 0.0f;
                (*(f32 *)((s8 *)(*(s32 *)(s32 * *)(D_80075518 + 0x44)) + 0xE0)) = 0.0f;
                (*(f32 *)((s8 *)(*(s32 *)(s32 * *)(D_80075518 + 0x44)) + 0xE4)) = 0.0f;
                (*(f32 *)((s8 *)(*(s32 *)(s32 * *)(D_80075518 + 0x44)) + 0xE8)) = 0.0f;
            }
        }
    } else {
        var_v1 = 0;
        if (var_v1 < D_80052774) {
            do {
                temp_v0_3 = *(s32 *)(s32 * *)(D_80075518 + 0x44) + 0xC0;
                temp_fv0f_2 = (((Rec_func_802BCA28_temp_v0_3 *) temp_v0_3)->m2C);
                var_v1 += 1;
                (((Rec_func_802BCA28_temp_v0_3 *) temp_v0_3)->m2C) = (f32) (temp_fv0f_2 + ((*(f32 *)0x21807C - temp_fv0f_2) * *(f32 *)0x218080));
            } while (var_v1 < D_80052774);
        }
        do {
            p8007555C = D_8007555C;
            temp_v0_4 = (4 * 0x30) + p8007555C;
        } while (0);
        p8007555C = D_8007555C;
        (((Rec_func_802BCA28_temp_v0_4 *) temp_v0_4)->m20) = (s32) (((Rec_func_802BCA28_D_8007555C *) p8007555C)->m110);
        p8007555C = D_8007555C;
        (((Rec_func_802BCA28_temp_v0_4 *) temp_v0_4)->m24) = (s32) (((Rec_func_802BCA28_D_8007555C *) p8007555C)->m114);
p8007555C = 0;
        p8007555C = D_8007555C;
        (((Rec_func_802BCA28_temp_v0_4 *) temp_v0_4)->m28) = (s32) (((Rec_func_802BCA28_D_8007555C *) p8007555C)->m118);
    }
}
