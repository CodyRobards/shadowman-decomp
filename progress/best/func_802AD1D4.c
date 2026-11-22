/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

M2C_UNK func_802401D0(f32 *, f32 *, M2C_UNK);  /* extern */
M2C_UNK func_802A7CD4();                            /* extern */
extern u8 D_8006A510[];
extern s32 D_8006A5B4;

typedef struct { unsigned char pad_0[12]; int field_C; unsigned char pad_10[16]; float field_20; unsigned char pad_24[16]; float field_34; unsigned char pad_38[8]; int field_40; unsigned char pad_44[16]; float field_54; float field_58; float field_5C; unsigned char pad_60[12]; float field_6C; int field_70; float field_74; } __repair_record_arg0;
void func_802AD1D4(void *arg0) {
    M2C_UNK *__base_D_8006A510;
    f32 sp10[3];
    f32 sp20[3];
    f32 sp30[3];
    f32 temp_a3;
    f32 temp_fv0f;
    f32 temp_t0;
    f32 temp_t1;

    func_802A7CD4(arg0);
    ((__repair_record_arg0*)arg0)->field_40 = 7;
    ((__repair_record_arg0*)arg0)->field_20 = (f32) *(f32 *)0x216658;
    ((__repair_record_arg0*)arg0)->field_34 = (f32) *(f32 *)0x21665C;
    sp10[0] = ((__repair_record_arg0*)arg0)->field_6C;
    sp10[1] = ((__repair_record_arg0*)arg0)->field_70;
    sp10[2] = ((__repair_record_arg0*)arg0)->field_74;
    temp_fv0f = *(f32 *)0x216660;
    sp10[0] = M2C_BITWISE(f64, (sp10[1] * temp_fv0f));
    sp10[2] *= temp_fv0f;
    temp_a3 = ((__repair_record_arg0*)arg0)->field_54;
    temp_t1 = ((__repair_record_arg0*)arg0)->field_5C;
    sp30[0] = temp_a3;
    temp_t0 = ((__repair_record_arg0*)arg0)->field_58;
    sp30[1] = temp_t0;
    sp30[2] = temp_t1;
    sp20[0] = (((__repair_record_arg0*)arg0)->field_54);
    sp20[1] = temp_t0;
    sp20[2] = temp_t1;
    D_8006A5B4 = 1;
    sp30[0] += M2C_BITWISE(f32, sp10[0]);
    sp30[1] += sp10[1];
    sp30[2] += sp10[2];
    func_802401D0(sp20, sp30, 0x41800000);
    __base_D_8006A510 = D_8006A510;
    if (M2C_FIELD(__base_D_8006A510, s32 *, 0x78) == 1) {
        ((__repair_record_arg0*)arg0)->field_C = (s32) (M2C_FIELD(M2C_FIELD(__base_D_8006A510, void **, 0x8C), s32 *, 0x1C) + (M2C_FIELD(M2C_FIELD(__base_D_8006A510, void **, 0x90), u16 *, 8) * 0x10));
    } else {
        ((__repair_record_arg0*)arg0)->field_C = 0;
    }
}
