/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -ffast-math -fno-schedule-insns2, tried by autopilot */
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

s32 func_80239A3C(f32);                         /* extern */
f32 func_802401D0(f32 *, f32 *, s32);           /* extern */
extern s32 D_8002D390;
extern s32 D_8006A510;
extern s32 D_8006A5B4;
extern s32 D_80075568;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x40, 0x44, 0x48, 0x4c, 0x50, 0x54, 0x58, 0x5c, 0x60, 0x70, 0x74], gap at: 0x64. */
typedef struct { float field_0; float field_4; float field_8; } __repair_record_arg0;
f32 func_802CA45C(void *arg0_in) {
  void * arg0;
    s32 *__base_D_80075568;
    s32 *__base_D_8006A510;
    f32 sp10[3];
    f32 sp20[3];
    f32 sp30[3];
    f32 temp_fs0f;
    f32 temp_ft1;
    f32 temp_ft1_2;
    f32 temp_ft1f;
    f32 temp_ft1f_2;
    f32 temp_ft2f;
    f32 temp_ft3;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    f32 temp_fv0f_4;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1_3;
    f32 temp_fv1_4;
    f32 temp_fv1f;
    f32 temp_fv1f_2;
    f32 temp_fv1f_3;
    f32 temp_fv1f_4;
    f32 var_fv0;
  arg0 = arg0_in;

    __base_D_80075568 = &D_80075568;
    func_80239A3C((*(f32 *)((s8 *)__base_D_80075568 + 0x1C)));
    temp_fs0f = *(f32 *)0x218614;
    temp_ft3 = *(f32 *)0x218618;
    sp10[2] = *(f32 *)0x21861C;
    sp10[1] = temp_fs0f;
    sp10[0] = temp_ft3;
    do {
  s8 *temp; temp = (s8 *)sp10; do { temp_ft1f = (*(f32 *)(temp + 4)); } while (0); } while (0);
    temp_ft1 = (*(f32 *)((s8 *)sp10 + 8));
    temp_fv1f = ((*(f32 *)((s8 *)&D_8002D390 + 0)) * temp_ft3) + (temp_ft1f * (*(f32 *)((s8 *)&D_8002D390 + 4))) + (temp_ft1 * (*(f32 *)((s8 *)&D_8002D390 + 8)));
    temp_fv0f = ((*(f32 *)((s8 *)&D_8002D390 + 0xC)) * temp_ft3) + (temp_ft1f * (*(f32 *)((s8 *)&D_8002D390 + 0x10))) + (temp_ft1 * (*(f32 *)((s8 *)&D_8002D390 + 0x14)));
    temp_fv1 = ((temp_ft1f * (*(f32 *)((s8 *)&D_8002D390 + 0x1C))) + (temp_ft1 * (*(f32 *)((s8 *)&D_8002D390 + 0x20)))) + (((*(f32 *)((s8 *)&D_8002D390 + 0x18)) * temp_ft3));
    sp20[0] = temp_fv1f;
    sp20[2] = temp_fv1;
    sp20[1] = temp_fv0f;
    temp_fv1f_2 = (((__repair_record_arg0*)arg0)->field_0);
    temp_fv1f_2 += temp_fv1f;
    sp20[0] = temp_fv1f_2;
    temp_fv0f_2 = temp_fv0f + (((__repair_record_arg0*)arg0)->field_4);
    temp_fv0f = *(f32 *)0x218620;
    sp20[1] = temp_fv0f_2;
    D_8006A5B4 = 3;
    temp_fv1_2 = (((__repair_record_arg0*)arg0)->field_8);
    temp_fv1_2 += temp_fv1;
    sp30[0] = temp_fv1f_2;
    sp30[1] = temp_fv0f_2 - temp_fv0f;
    sp20[2] = temp_fv1_2;
    sp30[2] = temp_fv1_2;
    func_802401D0(sp20, sp30, 0x40A00000);
    __base_D_8006A510 = &D_8006A510;
    if (((*(s32 *)((s8 *)__base_D_8006A510 + 0x78)) != 0) || (func_80239A3C((*(f32 *)((s8 *)__base_D_80075568 + 0x1C))), temp_ft2f = *(f32 *)0x218624, sp10[1] = temp_fs0f, sp10[0] = temp_ft2f, sp10[2] = *(f32 *)0x218628, temp_ft1f_2 = (*(f32 *)((s8 *)sp10 + 4)), temp_ft1_2 = (*(f32 *)((s8 *)sp10 + 8)), temp_fv1f_3 = ((*(f32 *)((s8 *)&D_8002D390 + 0)) * temp_ft2f) + (temp_ft1f_2 * (*(f32 *)((s8 *)&D_8002D390 + 4))) + (temp_ft1_2 * (*(f32 *)((s8 *)&D_8002D390 + 8))), temp_fv0f_3 = ((*(f32 *)((s8 *)&D_8002D390 + 0xC)) * temp_ft2f) + (temp_ft1f_2 * (*(f32 *)((s8 *)&D_8002D390 + 0x10))) + (temp_ft1_2 * (*(f32 *)((s8 *)&D_8002D390 + 0x14))), temp_fv1_3 = ((*(f32 *)((s8 *)&D_8002D390 + 0x18)) * temp_ft2f) + (temp_ft1f_2 * (*(f32 *)((s8 *)&D_8002D390 + 0x1C))) + (temp_ft1_2 * (*(f32 *)((s8 *)&D_8002D390 + 0x20))), sp20[0] = temp_fv1f_3, sp20[1] = temp_fv0f_3, sp20[2] = temp_fv1_3, temp_fv1f_4 = temp_fv1f_3 + (((__repair_record_arg0*)arg0)->field_0), sp20[0] = temp_fv1f_4, temp_fv0f_4 = temp_fv0f_3 + (((__repair_record_arg0*)arg0)->field_4), sp20[1] = temp_fv0f_4, temp_fv1_4 = temp_fv1_3 + (((__repair_record_arg0*)arg0)->field_8), sp30[0] = temp_fv1f_4, sp30[1] = temp_fv0f_4 - temp_fv0f, sp20[2] = temp_fv1_4, sp30[2] = temp_fv1_4, var_fv0 = func_802401D0(sp20, sp30, 0x41700000), ((*(s32 *)((s8 *)__base_D_8006A510 + 0x78)) != 0))) {
        var_fv0 = *(f32 *)0x21862C;
    }
    return var_fv0;
}
