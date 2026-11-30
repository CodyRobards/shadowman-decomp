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

void *func_80112E2C(void *, s32, s32, s32, s32);    /* extern */
f32 func_80113040(void *, s32);                     /* extern */
s32 func_801176C0(s32);                             /* extern */

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x40, 0x44], gap at: 0x38. */
void *func_80112AB0(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_fv0;
    s32 temp_a1;
    s32 temp_a3;
    s32 temp_fv1;
    s32 temp_s0;
    s32 temp_s0_2;
    void *temp_s2;
    void *temp_v0;
    void *temp_v0_2;

    if ((*(void **)((s8 *)arg1 + 0x24)) != NULL) {
        temp_s0 = (*(s32 *)((s8 *)arg1 + 4)) - (*(s32 *)((s8 *)arg1 + 0));
        temp_fs0 = *(f32 *)0x1023B4 - ((f32) (s32) ((func_80113040(arg1, arg3) / (f32) temp_s0) * (temp_fs0f = *(f32 *)0x1023AC)) * *(f32 *)0x1023B0);
        temp_v0 = (*(void **)((s8 *)arg1 + 0x24));
        temp_fv0 = (*(f32 *)((s8 *)temp_v0 + 0x20)) + (temp_fs0 * (f32) arg3);
        temp_fv1 = (s32) temp_fv0;
        (*(f32 *)((s8 *)temp_v0 + 0x20)) = (f32) (temp_fv0 - (f32) temp_fv1);
        temp_a1 = (*(s32 *)((s8 *)arg0 + 0x18)) + (((*(s32 *)((s8 *)arg1 + 0x18)) - (*(s32 *)((s8 *)arg1 + 4))) * 2);
        temp_a3 = (s32) (temp_a1 & 7) >> 1;
        temp_s0_2 = temp_a3 * 2;
        temp_v0_2 = func_80112E2C(arg0, temp_a1 - temp_s0_2, 0x280, temp_fv1 + temp_a3, arg4);
        (*(s32 *)((s8 *)temp_v0_2 + 0)) = (s32) (temp_s0_2 | 0x08000280);
        (*(s32 *)((s8 *)temp_v0_2 + 4)) = (s32) ((arg2 << 0x10) | ((arg3 * 2) & 0xFFFF));
        do { (*(s32 *)((s8 *)temp_v0_2 + 8)) = (s32) (0x05000000 | (*(u8 *)((s8 *)(*(void **)((s8 *)arg1 + 0x24)) + 0x27)) << 0x10 | (s32) (temp_fs0 * temp_fs0f) & 0xFFFF); } while (0);
        temp_s2 = temp_v0_2 + 8;
        temp_v0_2 = temp_s2 + 8;
        (*(s32 *)((s8 *)temp_s2 + 4)) = func_801176C0((*(s32 *)((s8 *)(*(void **)((s8 *)arg1 + 0x24)) + 0x14)));
        (*(s32 *)((s8 *)(*(void **)((s8 *)arg1 + 0x24)) + 0x24)) = 0;
        (*(s32 *)((s8 *)arg1 + 0x18)) = (s32) ((*(s32 *)((s8 *)arg1 + 0x18)) + (temp_fv1 - arg3));
    } else {
        temp_v0_2 = func_80112E2C(arg0, (*(s32 *)((s8 *)arg0 + 0x18)) - ((*(s32 *)((s8 *)arg1 + 4)) * 2), arg2, arg3, arg4);
    }
    return temp_v0_2;
}
