#define M2C_DEFINES
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (((struct { __typeof__(*(type_ptr)0) v; } *)((s8 *)(expr) + (offset)))->v)
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
M2C_UNK func_801186D0(M2C_UNK *, M2C_UNK *, s32);
M2C_UNK func_8021F8CC(f32, f32, void *, M2C_UNK, M2C_UNK, M2C_UNK, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
M2C_UNK func_80221CE8(M2C_UNK *, M2C_UNK *, M2C_UNK, s16, s32, M2C_UNK, f32, f32);
extern M2C_UNK D_100F80, D_20E204, D_8002D200, D_80075AA8;
s32 func_80269374(void) {
    union { unsigned char bytes[32]; struct { M2C_UNK value; } view_sp40; struct { unsigned char pad[24]; s32 value; } view_sp58; struct { unsigned char pad[25]; u8 value; } view_unksp59; struct { unsigned char pad[26]; u8 value; } view_unksp5A; struct { unsigned char pad[27]; u8 value; } view_unksp5B; } m2c_initial_frame;
    f32 temp_fs0 = *(f32 *)0x20E20C;
    m2c_initial_frame.view_sp58.value = M2C_FIELD(&D_80075AA8, u8 *, 0x6B) | 0x80808000;
    func_8021F8CC(*(f32 *)0x20E210, M2C_FIELD(&D_80075AA8, f32 *, 4) + temp_fs0, (void *)0x8002D204, 0x80808000, 0, 0, *(f32 *)0x8002d204, *(f32 *)0x8002D204, 0x18, 0x18, M2C_FIELD(M2C_FIELD(&D_80075AA8, void **, 0xC), s32 *, 4) + 0x200, M2C_FIELD(M2C_FIELD(&D_80075AA8, void **, 0xC), s32 *, 4), 0, 1, (s32)(u8)m2c_initial_frame.view_sp58.value, (s32)m2c_initial_frame.view_unksp59.value, (s32)m2c_initial_frame.view_unksp5A.value, (s32)m2c_initial_frame.view_unksp5B.value);
    func_801186D0(&m2c_initial_frame.view_sp40.value, &D_20E204, M2C_FIELD(&D_80075AA8, s32 *, 0x8C));
    f32 temp_fv1 = *(f32 *)0x20E218;
    func_80221CE8(&D_100F80, &m2c_initial_frame.view_sp40.value, 0x1A, (s16)(s32)(M2C_FIELD(&D_80075AA8, f32 *, 4) + temp_fs0 + *(f32 *)0x20E214), 0, *(s32 *)&m2c_initial_frame.view_sp58.value, temp_fv1, temp_fv1);
    return 1;
}
