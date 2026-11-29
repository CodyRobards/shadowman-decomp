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

f32 func_801132A0(void);                             /* extern */
f32 func_80113BE0();

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c, 0x48, 0x4c, 0x58, 0x5c, 0x68, 0x6c, 0x78, 0x7c, 0x88, 0x8c, 0x90, 0x94], gap at: 0x40. */
void func_8026CF68(void *arg0, f32 arg1, s32 arg2) {
    s32 sp10;
    s32 sp14;
    f32 temp_fa0;
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fs0_3;
    f32 temp_fs0f;
    f32 temp_fs0f_2;
    f32 temp_fs0f_3;
    f32 temp_fs1;
    f32 temp_fs1f;
    f32 temp_fs2;
    f32 temp_fs2f;
    f32 temp_fs3;
    f32 temp_fs3f;
    f32 temp_fs4;
    f32 temp_fs4f;
    f32 temp_fs5;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 var_fa0;
    s16 temp_a0_2;
    s32 temp_s6;
    s32 var_v0;
    
    s32 var_v1;
    char *var_s3;
    s32 temp_fp;
    s32 temp_s1;
    s32 temp_s5;
    u32 var_s4;
    void *temp_a0;
    void *temp_v0;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *var_s2;

    temp_v0 = (*(void **)((s8 *)arg0 + 0x64));
    temp_fv0 = *(f32 *)0x20E4EC;
    var_s3 = (*(u16 **)((s8 *)temp_v0 + 0x20));
    temp_fp = (*(u16 *)((s8 *)temp_v0 + 0x36));
    temp_s6 = (*(s32 *)((s8 *)temp_v0 + 0x28));
    var_s4 = 0;
    sp14 = (*(s32 *)((s8 *)temp_v0 + 0x24));
    temp_fs2 = arg1 * temp_fv0;
    sp10 = (*(s32 *)((s8 *)temp_v0 + 0x18));
    if (temp_fp != 0) {
        temp_fs3f = temp_fv0;
        var_s2 = var_s3 + 2;
        temp_fs3 = *(f32 *)0x20E4F0;
        temp_fs2f = *(f32 *)0x20E4F4;
        temp_fs4f = *(f32 *)0x20E4F8;
        temp_fs4 = *(f32 *)0x20E500;
        temp_fs5 = temp_fs2 * *(f32 *)0x20E4FC;
        do {
            temp_a0 = (*(u16 *)var_s3 * 6) + sp10;
            temp_fs1 = (f32) (*(s16 *)((s8 *)temp_a0 + 4));
            temp_fs0 = (f32) (*(s16 *)((s8 *)temp_a0 + 0));
            temp_s1 = (*(u16 *)((s8 *)var_s2 + 2));
            temp_s5 = (*(u16 *)((s8 *)var_s2 + 0));
            temp_fs0f = -sqrtf((temp_fs0 * temp_fs0) + (temp_fs1 * temp_fs1));
            temp_v1 = (temp_s1 * 8) + temp_s6;
            do { temp_fa0 = (temp_fs5 + temp_fs0f) * temp_fs3; } while (0);
            temp_a0_2 = (*(s16 *)((s8 *)temp_a0 + 2));
            temp_fs1f = (f32) temp_a0_2;
            (*(s8 *)((s8 *)temp_v1 + 4)) = 0x14;
            temp_fv0_2 = (((func_80113BE0(temp_fa0, temp_a0_2) * temp_fs3f) + temp_fs3f) * ((f32)(*(f32 *)0x20E504))) + ((f32)(*(f32 *)0x20E504));
            if (temp_fs2f <= temp_fv0_2) {
                var_v1 = (s32) (temp_fv0_2 - temp_fs2f) | 0x80000000;
                var_v0 = arg2 & 0xFF;
            } else {
                var_v0 = arg2 & 0xFF;
                var_v1 = (s32) temp_fv0_2;
            }
            (*(s8 *)((s8 *)temp_v1 + 5)) = (s8) var_v1;
            temp_fv0_3 = temp_fs1f * (f32) var_v0 * *(f32 *)0x20E508;
            temp_v1_2 = (temp_s1 * 8) + temp_s6;
            (*(u8 *)((s8 *)temp_v1_2 + 6)) = 0xFF;
            if (!(temp_fs2f <= temp_fv0_3)) {
                var_v0 = (s32) temp_fv0_3;
                var_fa0 = temp_fs0f + temp_fs2;
            } else {
                var_v0 = (s32) (temp_fv0_3 - temp_fs2f) | 0x80000000;
                var_fa0 = temp_fs0f + temp_fs2;
            }
            temp_fs0f_2 = temp_fs0 * *(f32 *)0x20E50C;
            (*(s8 *)((s8 *)temp_v1_2 + 7)) = (s8) (arg2 - var_v0);
            temp_fs0_2 = temp_fs1f * *(f32 *)0x20E510;
            temp_fs0f_3 = temp_fs0f_2 + (func_80113BE0(var_fa0 * temp_fs3) * temp_fs4f);
            var_s2 += 6;
            var_s4 += 1;
            temp_fs0_3 = (temp_fs0_2 + (-func_801132A0() * temp_fs4f)) * temp_fs4;
            temp_v1_3 = (temp_s5 * 4) + sp14;
            (*(s16 *)((s8 *)temp_v1_3 + 0)) = (s16) (s32) (temp_fs0f_3 * temp_fs4);
            (*(s16 *)((s8 *)temp_v1_3 + 2)) = (s16) (s32) temp_fs0_3;
            var_s3 += 6;
        } while (var_s4 < temp_fp);
    }
}
