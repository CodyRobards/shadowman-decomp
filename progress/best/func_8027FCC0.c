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

/* the jump table's data is not in the project: the switch below is cut where its jump was and its cases are not drafted (import the table's bytes, e.g. memory_regions.json for an overlay, and regenerate) */
M2C_UNK func_8023204C(f32, f32, void *);       /* extern */
M2C_UNK func_80270E5C();                            /* extern */
s32 func_802737A4();                                /* extern */
M2C_UNK func_80273E28(void);                     /* extern */
void *func_80280478();                              /* extern */
extern f32 D_8005E9E0[];
extern void *D_8006A4FC;
extern void *D_8007AFF8;
extern s32 D_8007B120;
extern M2C_UNK jtbl_214988;

void *func_8027FCC0(void) {
    f32 held_D_8005E9E0;
    void *ret;
    s32 temp_v0;
    u16 temp_v0_2;
    u8 temp_v1;
    void *temp_v1_2;

    held_D_8005E9E0 = D_8005E9E0[0];
    func_80270E5C();
    temp_v0 = func_802737A4();
    D_8007B120 = temp_v0;
    if (temp_v0 == 0) {
        do { do { do { do { temp_v0_2 = M2C_FIELD(D_8007AFF8, u16 *, 0xAC); } while (0); } while (0); } while (0); } while (0);
        M2C_FIELD(D_8007AFF8, u16 *, 0xAC) = (u16) (temp_v0_2 - 1);
        if ((temp_v0_2 << 0x10) <= 0) {
void *__repair_cached_pointer = D_8006A4FC;

            M2C_FIELD(D_8007AFF8, u16 *, 0xAC) = 0x14U;
            func_8023204C(M2C_FIELD(__repair_cached_pointer, f32 *, 0x24), M2C_FIELD(D_8006A4FC, f32 *, 0x28), D_8007AFF8);
            M2C_FIELD(D_8007AFF8, f32 *, 0xB4) = (f32) (held_D_8005E9E0 - *(f32 *)0x214980);
            return D_8007AFF8;
        }
    }
    if (M2C_FIELD(D_8006A4FC, f32 *, 0x28) > M2C_FIELD(D_8007AFF8, f32 *, 0xB4)) {
        M2C_FIELD(D_8006A4FC, f32 *, 0x28) = M2C_FIELD(D_8007AFF8, f32 *, 0xB4);
    }
    temp_v1 = M2C_FIELD(D_8007AFF8, u8 *, 0x3B);
    if (temp_v1 < 0x1AU) {
        ret = *(s32 *)((temp_v1 + (temp_v1 * 3)) + &jtbl_214988);
    } else {
        temp_v1_2 = M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C);
        M2C_FIELD(temp_v1_2, u16 *, 0x1C) = (u16) (M2C_FIELD(temp_v1_2, u16 *, 0x1C) | 0x60);
        func_80273E28();
        ret = func_80280478();
    }
    return ret;
}
