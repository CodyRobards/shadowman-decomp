/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O1 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

extern M2C_UNK D_80052770;
extern M2C_UNK D_80075518;
extern void *D_8007555C;
extern s32 D_8007BDF0;
extern s32 D_8007BE2C;

typedef struct { s32 w[3]; } __repair_words3;
typedef struct { unsigned char pad[68]; void * value; } __repair_field_44;
void func_802BCA28(void) {
    M2C_UNK *__base_D_80075518;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    s32 var_v1;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;

    if ((D_8007BDF0 == 0) || (D_8007BDF0 != D_8007BE2C)) {
        __base_D_80075518 = &D_80075518;
        temp_v0 = ((__repair_field_44 *)__base_D_80075518)->value + 0xC0;
        temp_fv0f = M2C_FIELD(temp_v0, f32 *, 0x2C);
        if (temp_fv0f != 0.0f) {
            M2C_FIELD(temp_v0, f32 *, 0x2C) = (f32) (temp_fv0f - (temp_fv0f * *(f32 *)0x218074));
            temp_v0_2 = ((__repair_field_44 *)__base_D_80075518)->value + 0xC0;
            if (fabsf(M2C_FIELD(temp_v0_2, f32 *, 0x2C)) < *(f32 *)0x218078) {
                M2C_FIELD(temp_v0_2, f32 *, 0x2C) = 0.0f;
                M2C_FIELD(((__repair_field_44 *)__base_D_80075518)->value, f32 *, 0xE0) = 0.0f;
                M2C_FIELD(((__repair_field_44 *)__base_D_80075518)->value, f32 *, 0xE4) = 0.0f;
                M2C_FIELD(((__repair_field_44 *)__base_D_80075518)->value, f32 *, 0xE8) = 0.0f;
            }
        }
    } else {
        var_v1 = 0;
        if (M2C_FIELD(&D_80052770, s32 *, 4) > 0) {
            __repair_rows: {
                temp_v0_3 = ((__repair_field_44 *)__base_D_80075518)->value + 0xC0;
                temp_fv0f_2 = M2C_FIELD(temp_v0_3, f32 *, 0x2C);
                var_v1 += 1;
                M2C_FIELD(temp_v0_3, f32 *, 0x2C) = (f32) (temp_fv0f_2 + ((*(f32 *)0x21807C - temp_fv0f_2) * *(f32 *)0x218080));
            }
if (var_v1 < M2C_FIELD(&D_80052770, s32 *, 4)) goto __repair_rows;
        }
        temp_v0_4 = (4 * 0x30) + D_8007555C;
        M2C_FIELD(temp_v0_4, __repair_words3 *, 0x20) = *(__repair_words3 *) ((s8 *) D_8007555C + 0x110);
    }
}
