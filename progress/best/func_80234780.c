/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

void *func_80233CD8(s32, s32);                      /* extern */
M2C_UNK func_80234A0C(f32 *, f32 *, f32 *, M2C_UNK *); /* extern */
M2C_UNK func_8023A154(); /* extern */
extern s32 D_8002D2B4;
extern M2C_UNK D_8005E910;
extern void *D_8005E9EC;
extern s32 D_8005EA14;
extern void *D_8005EA2C;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x68, 0x6c, 0x70, 0x74, 0x78, 0x7c, 0x88, 0x8c, 0x98, 0x9c], gap at: 0x80. */
void func_80234780(void) {
    f32 sp18[3];
    f32 sp28[3];
    f32 sp38[3];
    f32 sp48[3];
    f32 sp58[3];
    f32 *temp_a0;
    f32 *temp_fs0;
    f32 temp_fs0f;
    f32 temp_fs1;
    f32 temp_fs1f;
    void *temp_v0;

    temp_v0 = func_80233CD8(D_8005EA14, D_8002D2B4);
    temp_fs0 = *(f32 **)0x202330;
    D_8005E9EC = temp_v0;
    M2C_FIELD(D_8005EA2C, f32 *, 0x30) = (f32) (M2C_FIELD(D_8005EA2C, f32 *, 0) - M2C_FIELD(temp_v0, f32 *, 0x24));
    M2C_FIELD(D_8005EA2C, f32 *, 0x34) = (f32) (M2C_FIELD(D_8005EA2C, f32 *, 4) - M2C_FIELD(temp_v0, f32 *, 0x28));
    temp_fs0f = M2C_FIELD(D_8005EA2C, f32 *, 0xD0) / M2C_FIELD(D_8005EA2C, f32 *, 0xCC);
    M2C_FIELD(D_8005EA2C, f32 *, 0x38) = (f32) (M2C_FIELD(D_8005EA2C, f32 *, 8) - M2C_FIELD(temp_v0, f32 *, 0x2C));
    sp18[0] = M2C_FIELD(D_8005EA2C, f32 *, 0x30);
    sp18[1] = M2C_FIELD(D_8005EA2C, f32 *, 0x34);
    temp_a0 = D_8005EA2C + 0x6C;
    sp18[2] = M2C_FIELD(D_8005EA2C, f32 *, 0x38);
    func_8023A154(temp_fs0, temp_fs0f, temp_a0, temp_fs0, sp28, temp_a0);
    temp_fs1f = -temp_fs0f;
    sp28[0] += M2C_FIELD(D_8005EA2C, f32 *, 0x30);
    sp28[1] += M2C_FIELD(D_8005EA2C, f32 *, 0x34);
    sp28[2] += M2C_FIELD(D_8005EA2C, f32 *, 0x38);
    func_8023A154(temp_fs0, temp_fs1f, temp_fs0, sp38, D_8005EA2C + 0x6C);
    temp_fs1 = -M2C_BITS_F32(temp_fs0);
    sp38[0] += M2C_FIELD(D_8005EA2C, f32 *, 0x30);
    sp38[1] += M2C_FIELD(D_8005EA2C, f32 *, 0x34);
    sp38[2] += M2C_FIELD(D_8005EA2C, f32 *, 0x38);
    func_8023A154(M2C_PTR_FROM_F32(f32 *, temp_fs1), temp_fs1f, temp_fs0, sp48, D_8005EA2C + 0x6C);
    sp48[0] += M2C_FIELD(D_8005EA2C, f32 *, 0x30);
    sp48[1] += M2C_FIELD(D_8005EA2C, f32 *, 0x34);
    sp48[2] += M2C_FIELD(D_8005EA2C, f32 *, 0x38);
    func_8023A154(M2C_PTR_FROM_F32(f32 *, temp_fs1), temp_fs0f, temp_fs0, sp58, D_8005EA2C + 0x6C);
    sp58[0] += M2C_FIELD(D_8005EA2C, f32 *, 0x30);
    sp58[1] += M2C_FIELD(D_8005EA2C, f32 *, 0x34);
    sp58[2] += M2C_FIELD(D_8005EA2C, f32 *, 0x38);
    func_80234A0C(sp18, sp28, sp38, &D_8005E910);
    func_80234A0C(sp18, sp48, sp58, &D_8005E910 + 0x28);
    func_80234A0C(sp18, sp58, sp28, &D_8005E910 + 0x50);
    func_80234A0C(sp18, sp38, sp48, &D_8005E910 + 0x78);
}
