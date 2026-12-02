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
extern int D_8007BE74;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
extern s32 D_002C1E7C;
extern s32 D_80030E34;
extern f32 D_80044E9C;
extern s32 D_8004588C;
extern s32 D_800458F0;
extern s32 D_800753E4;
extern s32 D_80075518;
extern s32 D_8007BDE8;
extern s32 D_8007BDF0;
extern s32 D_8007BE70;
extern f32 D_8007BEB4;
extern u8 D_8007DB9B;
void func_8023959C();
void func_80239480();
void func_802C1EB4();

void func_802C296C(void) {
    void *temp_a0;
    s8 *base;
    s32 sum_1;
    s32 sum_2;

    base = (s8 *)&D_80075518;
    if ((M2C_FIELD(base, s32 *, 0x1C) & 0x01040000) || (D_800458F0 != 0) || (M2C_FIELD(base, u16 *, 0x1C) & 0x400) || (D_8007DB9B != 0) || (M2C_FIELD(((M2C_FIELD(base, s16 *, 4) * 0x38) + M2C_FIELD(base, s32 *, 0x30)), u16 *, 4) & 0x10) || (D_800753E4 != 0) || (D_80030E34 >= 3)) {
        D_8007BDF0 = 0;
        return;
    }
    {
        if ((M2C_FIELD(base, s16 *, 0) != -1) && (M2C_FIELD(((M2C_FIELD(base, s16 *, 0) * 0x38) + M2C_FIELD(base, s32 *, 0x30)), u16 *, 4) & 2)) {
            *(s32 *)(void * *)(D_8007BDE8 + 8) = (void *) *(void * *)(D_8007BDE8 + 0);
            return;
        }
        if ((M2C_FIELD(base, s16 *, 2) != -1) && (M2C_FIELD(((M2C_FIELD(base, s16 *, 2) * 0x38) + M2C_FIELD(base, s32 *, 0x30)), u16 *, 4) & 2)) {
            *(s32 *)(void * *)(D_8007BDE8 + 8) = (void *) *(void * *)(D_8007BDE8 + 4);
            return;
        }
        sum_1 = D_8007BDE8 + 0;
        if (*(s32 *)(void * *)sum_1 != NULL) {
            *(s32 *)(void * *)(D_8007BDE8 + 8) = (void *) *(void * *)(D_8007BDE8 + 0);
            return;
        }
        if (*(s32 *)(void * *)(D_8007BDE8 + 4) != NULL) {
            *(s32 *)(void * *)(D_8007BDE8 + 8) = (void *) *(void * *)(D_8007BDE8 + 4);
            return;
        }
        D_8004588C = 2;
        D_8007BE74 = 0;
        D_8007BEB4 = *(f32 *)0x218380;
        D_80044E9C = *(f32 *)0x218384;
        if (*(s32 *)(void * *)(D_8007BDE8 + 8) != NULL) {
            sum_2 = D_8007BDE8 + 8;
            temp_a0 = M2C_FIELD(*(s32 *)(void * *)sum_2, void **, 0x88);
            *(s32 *)(void * *)(D_8007BDE8 + 8) = NULL;
            if (M2C_FIELD(temp_a0, s16 *, 0x16) != 0x10) {
                func_802C1EB4(temp_a0, M2C_FIELD(temp_a0, s32 *, 8));
            }
        }
        func_8023959C(&D_002C1E7C);
        func_80239480(&D_002C1E7C);
        return;
    }
block_8:
    D_8007BDF0 = 0;
}
