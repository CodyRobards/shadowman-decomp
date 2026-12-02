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
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

s32 func_80118630();
s32 func_8011B51C();
extern s32 D_800286A0;

typedef struct { u8 pad_0[0x28]; s32 * f28; u8 pad_2C[0xC]; s32 f38; } PtrRec_temp_s4;
void *func_80119C48(void *arg0, s16 *arg1, s32 arg2, s32 arg3, void *arg4) {
    s32 *__base_D_800286A0;
    s32 var_s3;
    s32 temp_a0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a2;
    s32 var_s2;
    s32 var_s2_entry;
    s32 var_s5;
    void *temp_s0;
    void *temp_s4;
    void *var_a0;
    void *var_a1;
    void *var_s0;
    void *var_s1;

    var_a0 = arg0;
    var_s1 = (void *)((s32)arg3);
    var_a2 = arg2;
    var_s5 = var_a2;
    temp_s4 = var_a0;
    var_s3 = *arg1;
    var_a1 = var_s1;
    if (*((PtrRec_temp_s4 *) temp_s4)->f28 == 0) {
        M2C_FIELD(var_a1, s32 *, 0) = (s32) ((var_s3 & 0xFFFFFF) | 0x02000000);
        M2C_FIELD(var_a1, s32 *, 4) = (s32) (var_s5 * 2);
        return var_s1 + 8;
    }
    var_s0 = var_s1 - 4;
    if (var_s5 != 0) {
loop_5:
        var_s2_entry = var_s5;
        if (((PtrRec_temp_s4 *) temp_s4)->f38 == 0) {
            temp_v0 = func_8011B51C((s32) var_a0);
            __base_D_800286A0 = &D_800286A0;
            (*__base_D_800286A0) = temp_v0;
            if (temp_v0 == 0) {
            do { M2C_FIELD(var_s1, s32 *, 0) = (s32) ((var_s3 & 0xFFFFFF) | 0x02000000); } while (0);
            do { M2C_FIELD(var_s1, s32 *, 4) = (s32) (var_s5 * 2); } while (0);
            return var_s1 + 8;
        }
            else {
                func_80118630(temp_v0, 0x200);
                ((PtrRec_temp_s4 *) temp_s4)->f38 = 0x100;
                goto block_8;
            }}
block_8:
        temp_v1 = ((PtrRec_temp_s4 *) temp_s4)->f38;
        if (temp_v1 < var_s5) {
            var_s2 = temp_v1;
        }
        var_a2 = (*__base_D_800286A0) & 7;
        temp_a0 = var_s2 * 2;/*__repair_loop_weight*/do { temp_a0 = temp_a0 + var_a2;} while (0);
        temp_v1_2 = var_s3 & 7;
        if (temp_v1_2 != 0) {
            var_a1 = 8 - temp_v1_2;
        } else {
            var_a1 = NULL;
        }
        temp_s0 = var_s0 + 8;
        M2C_FIELD(temp_s0, s32 *, -4) = (s32) (((s32) (var_s3 + var_a1) & 0xFFFF) | 0x08000000);
        M2C_FIELD(var_s0, s32 *, 8) = (s32) ((temp_a0 - ((temp_a0 & 7) - 8)) & 0xFFFF);
        var_s0 = temp_s0 + 8;
        var_s1 += 0x10;
        M2C_FIELD(var_s0, s32 *, -4) = 0x04000000;
        M2C_FIELD(temp_s0, s32 *, 8) = (s32) (((*__base_D_800286A0) & 0x1FFFFFFF) - var_a2);
        if ((var_a2 != 0) || (var_a1 != NULL)) {
            var_s0 += 8;
            var_s1 += 8;
            M2C_FIELD(var_s0, s32 *, -4) = (s32) (((s32) (var_s3 + var_a2 + var_a1) & 0xFFFFFF) | 0x0A000000);
            M2C_FIELD(var_s0, s32 *, 0) = (s32) ((var_s3 << 0x10) | ((var_s2 * 2) & 0xFFFF));
        }
        var_s5 -= var_s2;
        temp_v0_2 = var_s2 * 2;
do {
        var_s3 += temp_v0_2; } while (0);
        var_a0 = ((PtrRec_temp_s4 *) temp_s4)->f38 - var_s2;
        (*__base_D_800286A0) += temp_v0_2;
        ((PtrRec_temp_s4 *) temp_s4)->f38 = (s32) var_a0;
        if (var_s5 == 0) {
            goto block_17;
        }
        goto loop_5;
    }
block_17:
    return var_s1;
}
