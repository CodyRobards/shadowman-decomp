typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
void func_802403F8(s32, s32, s32, s32);
void func_8026F8E8(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8028C1F4(void *, void *);
extern s32 D_00212078;
extern void *D_8006A4FC;
extern s32 D_8006A510;
extern void *D_8007AFF8;
void func_8028C0E8(void) {
    void *p8007AFF8;
    s32 *__base_D_00212078;
    s32 *hoist_D_8006A510;
    f32 sp28, sp2C, sp30, sp38, sp3C, sp40;
    f32 temp_fv1f, temp_fv0;
    void *object;
    temp_fv1f = M2C_FIELD(D_8006A4FC, f32 *, 0x24);
    sp38 = temp_fv1f;
    temp_fv0 = M2C_FIELD(D_8006A4FC, f32 *, 0x28) + *(f32 *)0x215338;
    sp3C = temp_fv0;
    sp40 = M2C_FIELD(D_8006A4FC, f32 *, 0x2C);
    sp30 = sp40;
    sp2C = temp_fv0 + *(f32 *)0x21533C;
    func_802403F8((s32)&sp38, (s32)&sp28, 0x41200000, 1);
    func_8026F8E8(*(s32 *)&sp38, *(s32 *)&sp3C, *(s32 *)&sp40, *(s32 *)&sp28, *(s32 *)&sp2C, *(s32 *)&sp30, 0xFF, 0, 0xFF);
    hoist_D_8006A510 = &D_8006A510;
    if (M2C_FIELD(hoist_D_8006A510, s32 *, 0x78) == 1 && M2C_FIELD(hoist_D_8006A510, f32 *, 0x84) > 0.0f) {
void *__branch_p8007AFF8;

        do {
            __branch_p8007AFF8 = D_8007AFF8;
            object = __branch_p8007AFF8;
        } while (0);
        __base_D_00212078 = &D_00212078;
        *(f32 *)((u8 *)object + 0xB0) = M2C_FIELD(__base_D_00212078, f32 *, (((*(u8 *)((u8 *)object + 0x40)) * 0x1B) << 2) + 0x30) - M2C_FIELD(hoist_D_8006A510, f32 *, 0x84);
        return;
    }
    p8007AFF8 = D_8007AFF8;
    M2C_FIELD(p8007AFF8, f32 *, 0xB0) = *(f32 *)0x215340;
}
