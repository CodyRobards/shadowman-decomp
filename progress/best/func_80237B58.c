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
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -ffast-math, tried by autopilot */

u8 *func_8021E320();
s32 func_8021E3BC();
s32 func_80239FCC();
s32 func_8023A048();

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x40, 0x44, 0x48, 0x4c, 0x50, 0x54, 0x58, 0x68, 0x6c, 0x78, 0x7c, 0x88, 0x8c, 0x90, 0x94], gap at: 0x5c. */
void func_80237B58(void *arg0, void *arg1) {
    f32 sp10[3];
    f32 sp20[3];
    f32 sp30[3];
    f32 inverseLength;
    f32 minProjection;
    f32 zero;
    s32 intensity;
    s8 *colors;
    s8 *endComponents;
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_fs2;
    f32 temp_fs2f;
    f32 temp_fs3;
    f32 temp_ft0;
    f32 temp_ft0_3;
    f32 temp_ft0f;
    f32 temp_ft0f_2;
    f32 temp_ft1;
    f32 temp_ft1_2;
    f32 temp_ft1f;
    f32 temp_ft1f_2;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1f;
    f32 temp_fv1f_2;
    f32 var_fv1;
    char *var_a1;
    s32 var_a0;
    s32 var_a2;
    s32 var_s4;
    s32 var_v0;
    u8 *temp_v0;
    u8 *var_s3;
    void *temp_a0;
    
    void *temp_s2;
    void *var_a3;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;

    temp_s2 = (*(s32 **)((s8 *)arg0 + 0x64));
    var_s4 = 0;
    temp_v0 = func_8021E320((*(u16 *)((s8 *)temp_s2 + 0x32)));
    var_s3 = temp_v0;
    if (temp_v0 != NULL)
    {
        temp_ft0 = (*(f32 *)((s8 *)arg1 + 0x24));
        sp10[0] = temp_ft0;
        do
        {
          temp_ft1 = (*(f32 *)((s8 *)arg1 + 0x30));
        }
        while (0);
        sp10[1] = temp_ft1;
        temp_ft0f = (*(f32 *)((s8 *)arg1 + 0x3C));
        sp10[2] = temp_ft0f;
        temp_fv1f = ((f32) (*(s16 *)((s8 *)temp_s2 + 0xC)) + (*(f32 *)((s8 *)arg0 + 0x24))) - (*(f32 *)((s8 *)arg1 + 0));
        sp30[0] = temp_fv1f;
        temp_fv1 = ((f32) (*(s16 *)((s8 *)temp_s2 + 0xE)) + (*(f32 *)((s8 *)arg0 + 0x28))) - (*(f32 *)((s8 *)arg1 + 4));
        sp30[1] = temp_fv1;
        temp_fv0f = ((f32) (*(s16 *)((s8 *)temp_s2 + 0x10)) + (*(f32 *)((s8 *)arg0 + 0x2C))) - (*(f32 *)((s8 *)arg1 + 8));
        sp30[2] = temp_fv0f;
        temp_ft1f = (*(f32 *)((s8 *)arg1 + 0xC));
        temp_fv0 = (f32) (*(u16 *)((s8 *)temp_s2 + 0x12));
        temp_fs0 = temp_fv0 + temp_ft1f;
        temp_ft0 *= temp_fv1f;
        temp_ft1 *= temp_fv1;
        temp_ft0f *= temp_fv0f;
        temp_ft0 += temp_ft1;
        temp_ft0 += temp_ft0f;
        temp_fs0 *= temp_fs0;
        if (temp_fs0 < ((temp_fv1f * temp_fv1f) + (temp_fv1 * temp_fv1) + (temp_fv0f * temp_fv0f))) return;
        (void)&zero;
        zero = 0.0f;
        temp_fs0 = temp_ft1f;
        if (temp_ft0 < zero)
        {
            f32 dotSquared;
            temp_ft0 = temp_ft0 * temp_ft0;
            temp_fs0 = temp_fv0 * temp_fv0;
            if (temp_fs0 < temp_ft0) return;
            temp_fs0 = temp_ft1f;
        }
        {
            f32 outerRadius;
            f32 innerRadius;
            outerRadius = (*(f32 *)((s8 *)arg1 + 0x10));
            innerRadius = (*(f32 *)((s8 *)arg1 + 0x14));
            temp_a0 = arg0 + 0x34;
            temp_fs3 = (outerRadius - innerRadius) / temp_fs0;
            temp_fs2 = (*(f32 *)((s8 *)arg1 + 0x18)) * *(f32 *)0x202454;
            
            temp_fs2f = innerRadius;
            func_80239FCC(sp10, sp10, temp_a0);
            *(struct Position { f32 x, y, z; } *)sp20 = *(struct Position *)arg1;
            temp_fs0f = *(f32 *)0x202458;
            inverseLength = temp_fs0f / temp_fs0;
            func_8023A048(sp20, sp20, temp_a0);
            var_a1 = (*(char **)((s8 *)temp_s2 + 0x18));
            var_a0 = (*(u16 *)((s8 *)temp_s2 + 0x32));
            if (--var_a0 != -1)
            {
                minProjection = *(f32 *)0x20245C;
                endComponents = (s8 *)var_a1 + 4;
                do
                {
                    temp_ft1f_2 = (f32) *(s16 *)var_a1 - sp20[0];
                    sp30[0] = temp_ft1f_2;
                    temp_ft1_2 = (f32) (*(s16 *)((s8 *)endComponents + (-2))) - sp20[1];
                    sp30[1] = temp_ft1_2;
                    temp_ft0f_2 = (f32) (*(s16 *)((s8 *)endComponents + 0)) - sp20[2];
                    temp_ft0_3 = (sp10[0] * temp_ft1f_2) + (sp10[1] * temp_ft1_2) + (sp10[2] * temp_ft0f_2);
                    var_v0 = 0;
                    sp30[2] = temp_ft0f_2;
                    do { do { if (!(minProjection < temp_ft0_3)) goto storeIntensity; } while (0); } while (0);
                    if (temp_ft0_3 < temp_fs0)
                    {
                        var_fv1 = ((temp_ft1f_2 * temp_ft1f_2) + (temp_ft1_2 * temp_ft1_2) + (temp_ft0f_2 * temp_ft0f_2)) - (temp_ft0_3 * temp_ft0_3);
                        if (var_fv1 < zero)
                        {
                            var_fv1 = zero;
                        }
                        temp_fv0f_2 = temp_fs2f + (temp_ft0_3 * temp_fs3);
                        if (var_fv1 < (temp_fv0f_2 * temp_fv0f_2))
                        {
                            do { temp_fv1f_2 = temp_fs0f - (sqrtf(var_fv1) / temp_fv0f_2); } while (0);
                            var_v0 = (s32) (temp_fv1f_2 * temp_fv1f_2 * (temp_fs0f - (temp_ft0_3 * inverseLength)) * temp_fs2);
                            if (var_v0 != 0)
                            {
                                var_s4 += 1;
                            }
                        }
                    }
                storeIntensity:
                    *(u8 *)var_s3 = (u8) var_v0;
                    var_s3 += 1;
                    endComponents += 6;
                    var_a1 += 6;
                } while (--var_a0 != -1);
            }
            if (var_s4 != 0)
            {
                var_a3 = (*(s8 **)((s8 *)temp_s2 + 0x20));
                colors = (*(s8 **)((s8 *)temp_s2 + 0x28));
                var_a2 = (*(u16 *)((s8 *)temp_s2 + 0x36));
                if (--var_a2 != -1)
                {
                    do
                    {
                        intensity = temp_v0[(*(u16 *)((s8 *)var_a3 + 0))];
                        if (intensity != 0)
                        {
                            s8 *color;
                            color = colors + ((*(u16 *)((s8 *)var_a3 + 4)) * 8);
                            var_v1_2 = (*(u8 *)((s8 *)color + 4)) + intensity;
                            if ((s32) var_v1_2 >= 0x100)
                            {
                                var_v1_2 = 0xFF;
                            }
                            (*(u8 *)((s8 *)color + 4)) = (u8) var_v1_2;
                            var_v1_3 = (*(u8 *)((s8 *)color + 5)) + intensity;
                            if ((s32) var_v1_3 >= 0x100)
                            {
                                var_v1_3 = 0xFF;
                            }
                            (*(u8 *)((s8 *)color + 5)) = (u8) var_v1_3;
                            var_v1_4 = (*(u8 *)((s8 *)color + 6)) + intensity;
                            if ((s32) var_v1_4 >= 0x100)
                            {
                                var_v1_4 = 0xFF;
                            }
                            (*(u8 *)((s8 *)color + 6)) = (u8) var_v1_4;
                        }
                        var_a3 += 6;
                    } while (--var_a2 != -1);
                }
                func_8021E3BC(temp_v0);
            }
        }
    }
}


