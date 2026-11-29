/* machine draft (m2c) for ido-5.3 -g -mips2 -G 0 -non_shared -Xcpluscomm -Wab,-r4300_mul, tried by autopilot */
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

/* the jump table's data is not in the project: the switch below is cut where its jump was and its cases are not drafted (import the table's bytes, e.g. memory_regions.json for an overlay, and regenerate) */
f32 func_8023B800(M2C_UNK *, void *);               /* extern */
M2C_UNK func_802546D0(void *, M2C_UNK);             /* extern */
M2C_UNK func_80254770(void *, M2C_UNK);             /* extern */
M2C_UNK func_8025BF10(void *);                      /* extern */
extern s32 D_8002DC40;
extern M2C_UNK D_8007558C;

void func_802548FC(void) {
    s32 unset_a0;
    u32 temp_v1;
    void *temp_s0;
    void *temp_s1;
    void *temp_s2;
    void *temp_s5;

    temp_s5 = unset_a0;
    temp_s2 = M2C_FIELD(temp_s5, M2C_UNK **, 8);
    temp_s1 = M2C_FIELD(temp_s2, M2C_UNK **, 0x6C);
    temp_s0 = M2C_FIELD(temp_s2, M2C_UNK **, 0x68);
    if ((func_8023B800(&D_8007558C, temp_s2) < *(f32 *)0x203414) && (M2C_FIELD(temp_s1, u8 *, 0x14) == 0) && (M2C_FIELD(temp_s1, u32 *, 0) != 1)) {
        D_8002DC40 = 1;
    }
    if ((M2C_FIELD(temp_s5, s16 *, 0x14) == 0x12A) && (M2C_FIELD(temp_s1, u32 *, 0) == 3)) {
        func_8025BF10(temp_s5);
        return;
    }
    if ((M2C_FIELD(temp_s1, u8 *, 0x14) == 0) && (M2C_FIELD(temp_s1, s32 *, 0x18) & 8) && ((temp_v1 = M2C_FIELD(temp_s1, u32 *, 0), (temp_v1 == 1)) || (temp_v1 == 3) || (temp_v1 == 4))) {
        if (M2C_FIELD(temp_s1, s32 *, 0x18) & 0x10) {
            if (M2C_FIELD(temp_s1, u32 *, 0) == 1) {
                func_802546D0(temp_s2, 0x471C4000);
            } else {
                func_80254770(temp_s2, 0x471C4000);
            }
        } else {
            func_802546D0(temp_s2, 0x471C4000);
        }
    }
    if (temp_s0 != NULL) {
        if (((M2C_FIELD(temp_s1, s32 *, 0x1C) != 0) || (M2C_FIELD(temp_s1, u32 *, 0) == 0)) && ((u32) M2C_FIELD(temp_s1, u32 *, 0) < 0x10U)) {

        }
    } else if ((u32) M2C_FIELD(temp_s1, u32 *, 0) < 0xEU) {

    }
}
