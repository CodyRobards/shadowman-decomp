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

s32 func_8021E990(f32, f32, s32 *, u8, s32, s32, s32); /* extern */
s32 func_80296738(s32);                             /* extern */
extern s32 D_8002C1B0;
extern s32 D_800619F0;

void func_802AD4A4(void *arg0) {
    s32 *__base_D_8002C1B0;
    f32 temp_fv0;
    f32 temp_fv0f;
    s32 temp_v0;
    s32 var_v1;

    temp_v0 = func_80296738((*(s32 *)((s8 *)arg0 + 0x40)));
    __base_D_8002C1B0 = &D_8002C1B0;
    (*__base_D_8002C1B0) = temp_v0;
    if (temp_v0 != 0) {
        f32 temp;
        temp = *(f32 *)((s8 *)arg0 + 0x34);
        temp_fv0 = temp;
        temp_fv0f = *(f32 *)0x21666C;
        if (!(temp_fv0f <= temp_fv0)) {
            var_v1 = (s32) temp_fv0;
        } else {
            var_v1 = (s32) (temp_fv0 - temp_fv0f); var_v1 = var_v1 | 0x80000000;
        }
        func_8021E990((*(f32 *)((s8 *)arg0 + 0x54)), (*(f32 *)((s8 *)arg0 + 0x58)), __base_D_8002C1B0, (*(u8 *)((s8 *)&D_800619F0 + 2)), (*(s32 *)((s8 *)arg0 + 0x5C)), (*(f32 *)((s8 *)arg0 + 0x20)), (*__base_D_8002C1B0) + (var_v1 * 0x10));
    }
}
