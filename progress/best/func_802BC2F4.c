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

extern M2C_UNK D_80052770;
extern M2C_UNK D_80075518;
extern void *D_8007555C;
extern s32 D_800755F8;
extern s32 D_8007BDF0;
extern s32 D_8007BE2C;

void func_802BC2F4(void) {
    f32 temp_f4;
    f32 temp_f4_2;
    s32 temp_a0;
    s32 temp_a1;
    s32 var_a0;
    s32 var_a0_2;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;

    if ((D_800755F8 == 0) && (D_8007BDF0 != 0)) {
        if (D_8007BDF0 == D_8007BE2C) {
            if (M2C_FIELD(&D_80075518, u16 *, 0x1C) & 0x400) {
                goto block_4;
            }
            var_a0 = 0;
            if (M2C_FIELD(&D_80052770, s32 *, 4) > 0) {
                __repair_rows: {
                    temp_v0 = M2C_FIELD(&D_80075518, s32 *, 0x44) + 0x90;
                    temp_f4 = M2C_FIELD(temp_v0, f32 *, 0x2C);
                    var_a0 += 1;
                    M2C_FIELD(temp_v0, f32 *, 0x2C) = (f32) (temp_f4 + ((*(f32 *)0x218028 - temp_f4) * *(f32 *)0x21802C));
                }
if (var_a0 < M2C_FIELD(&D_80052770, s32 *, 4)) goto __repair_rows;
            }
            temp_v0_2 = (3 * 0x30) + D_8007555C;
            M2C_FIELD(temp_v0_2, s32 *, 0x20) = (s32) M2C_FIELD(D_8007555C, s32 *, 0x110);
            M2C_FIELD(temp_v0_2, s32 *, 0x24) = (s32) M2C_FIELD(D_8007555C, s32 *, 0x114);
            M2C_FIELD(temp_v0_2, s32 *, 0x28) = (s32) M2C_FIELD(D_8007555C, s32 *, 0x118);
        } else {
            goto block_5;
        }
    } else {
block_4:
block_5:
        temp_a1 = 3 * 0x30;
        if (M2C_FIELD((temp_a1 + M2C_FIELD(&D_80075518, s32 *, 0x44)), f32 *, 0x2C) != 0.0f) {
            var_a0_2 = 0;
            if (M2C_FIELD(&D_80052770, s32 *, 4) > 0) {
                do {
                    temp_v0_3 = temp_a1 + M2C_FIELD(&D_80075518, s32 *, 0x44);
                    temp_f4_2 = M2C_FIELD(temp_v0_3, f32 *, 0x2C);
                    var_a0_2 += 1;
                    M2C_FIELD(temp_v0_3, f32 *, 0x2C) = (f32) (temp_f4_2 - (temp_f4_2 * *(f32 *)0x218018));
                } while (var_a0_2 < M2C_FIELD(&D_80052770, s32 *, 4));
            }
            temp_a0 = 3 * 0x30;
            temp_v0_4 = temp_a0 + M2C_FIELD(&D_80075518, s32 *, 0x44);
            if (fabs((f64) M2C_FIELD(temp_v0_4, f32 *, 0x2C)) < *(f64 *)0x218020) {
                M2C_FIELD(temp_v0_4, f32 *, 0x2C) = 0.0f;
                M2C_FIELD((temp_a0 + M2C_FIELD(&D_80075518, s32 *, 0x44)), s32 *, 0x20) = 0;
                M2C_FIELD((temp_a0 + M2C_FIELD(&D_80075518, s32 *, 0x44)), s32 *, 0x24) = 0;
                M2C_FIELD((temp_a0 + M2C_FIELD(&D_80075518, s32 *, 0x44)), s32 *, 0x28) = 0;
            }
        }
    }
}
