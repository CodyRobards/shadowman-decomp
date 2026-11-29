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
s32 func_80113AD0();
s32 func_8023A0DC();
f32 func_802759C4(void);
s32 func_802A5EC4();
extern s32 D_217A8C;
extern void *D_8006A4FC;
extern s32 D_80075568;
extern void *D_8007AFF8;
void func_8028F77C(s32 arg0, s32 arg1) {
    f32 sp18[3];
    f32 sp28[3];
    f32 temp_fa0;
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fs0f;
    f32 temp_fv1;
    s32 temp_v1;
    f32 temp;
    func_8023A0DC(0, 0, 0x42B40000, sp18, D_8006A4FC + 0x34);
    __repair_rows: { temp_fs0f = *(f32 *)0x2155FC; }
    if (0) goto __repair_rows;
    sp18[0] += (*(f32 *)((s8 *)D_8006A4FC + 0x24));
    do { do { sp18[1] += (*(f32 *)((s8 *)D_8006A4FC + 0x28)) + temp_fs0f; } while (0); } while (0);
    sp18[2] += (*(f32 *)((s8 *)D_8006A4FC + 0x2C));
    do { } while (0);
    temp_fs0 = (f32)((func_80113AD0() % 60) + 1);
    do { temp_v1 = func_80113AD0() % 60; } while (0);
    temp = (*(f32 *)((s8 *)D_80075568 + 0x24)) - (*(f32 *)((s8 *)D_8006A4FC + 0x24));
    temp_fv1 = *(f32 *)0x215600;
    temp_fs0_2 = temp_fs0 - temp_fv1;
    sp28[0] = temp + temp_fs0_2;
    temp_fa0 = (((*(f32 *)((s8 *)D_80075568 + 0x28)) - (*(f32 *)((s8 *)D_8006A4FC + 0x28))) - temp_fs0f) + ((f32)(temp_v1 + 1) - temp_fv1);
    sp28[1] = temp_fa0;
    sp28[2] = ((*(f32 *)((s8 *)D_80075568 + 0x2C)) - (*(f32 *)((s8 *)D_8006A4FC + 0x2C))) - temp_fs0_2;
    sp28[1] = func_802759C4();
    func_802A5EC4(sp18, sp28, &D_217A8C, 0, 1, (s32)(*(u8 *)((s8 *)D_8007AFF8 + 0x40)));
}
