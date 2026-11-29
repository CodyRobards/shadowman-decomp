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

f32 func_8022EBE8(f32);                             /* extern */
void *func_80296BC0(s32, M2C_UNK, M2C_UNK *);            /* extern */
extern M2C_UNK D_80036BE0;

typedef struct { s32 w[3]; } __repair_words3;
typedef struct { u8 pad_0[0x24]; f32 f24; f32 f28; f32 f2C; f32 f30; f32 f34; f32 f38; u8 pad_3C[0x10]; f32 f4C; f32 f50; f32 f54; u8 pad_58[0x1B]; s8 f73; } PtrRec_temp_v0;
void *func_80299248(s32 arg0) {
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fv0f;
    void *temp_v0;
    f32 temp;

    temp_v0 = func_80296BC0(arg0, 0, &D_80036BE0);
    if (temp_v0 != NULL) {
        temp = *(f32 *)0x215A08;
        temp_fs0 = temp;
        ((PtrRec_temp_v0 *) temp_v0)->f73 = 0;
        ((PtrRec_temp_v0 *) temp_v0)->f4C = (f32) *(f32 *)0x215A0C;
        ((PtrRec_temp_v0 *) temp_v0)->f24 = func_8022EBE8(temp_fs0);
        ((PtrRec_temp_v0 *) temp_v0)->f28 = func_8022EBE8(temp_fs0);
        ((PtrRec_temp_v0 *) temp_v0)->f2C = func_8022EBE8(temp_fs0);
        temp_fs0_2 = *(f32 *)0x215A10;
        ((PtrRec_temp_v0 *) temp_v0)->f30 = func_8022EBE8(temp_fs0_2);
        ((PtrRec_temp_v0 *) temp_v0)->f34 = func_8022EBE8(temp_fs0_2);
        ((PtrRec_temp_v0 *) temp_v0)->f38 = func_8022EBE8(temp_fs0_2);
        M2C_FIELD(temp_v0, __repair_words3 *, 0xC) = *(__repair_words3 *) ((s8 *) temp_v0 + 0x0);
        temp_fv0f = *(f32 *)0x215A14;
        ((PtrRec_temp_v0 *) temp_v0)->f54 = temp_fv0f;
        ((PtrRec_temp_v0 *) temp_v0)->f50 = temp_fv0f;
    }
    return temp_v0;
}
