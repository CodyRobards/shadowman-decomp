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

u32 func_80113AD0(void); /* matched callee */
s32 func_80271F88(s32, s32); /* matched callee */
s32 func_8028D200(f32); /* matched callee */
M2C_UNK func_8028CD34(); /* extern */
extern u16 D_80036270;
extern s32 D_80036944;
extern void *D_8006A4FC;
extern void *D_8007AFF8;
extern u16 D_8007B240;
extern u8 D_8007B242;
extern u16 D_8007B244;

void func_8028C94C(void) {
    s16 temp_a1;
    s16 var_v1;
    u16 temp_v0;
    u16 temp_v0_2;
    u16 temp_v0_4;
    u16 temp_v1;
    u16 temp_v1_2;
    u32 temp_ret;
    void *temp_v0_3;
    void *var_a0;

    temp_v0 = *((M2C_FIELD(D_8007AFF8, u16 *, 0x9A) * 6) + &D_80036270);
    M2C_FIELD(D_8007AFF8, u16 *, 0x9E) = temp_v0;
    if ((s16) temp_v0 == -1) {
        M2C_FIELD(D_8007AFF8, u16 *, 0x9A) = 0U;
        M2C_FIELD(D_8007AFF8, u16 *, 0x9E) = (u16) D_80036270;
    }
    temp_v1 = M2C_FIELD(D_8007AFF8, u16 *, 0x9A);
    M2C_FIELD(D_8007AFF8, u16 *, 0xA0) = (u16) M2C_FIELD(((temp_v1 * 6) + &D_80036270), u16 *, 2);
    temp_a1 = (s16) M2C_FIELD(D_8007AFF8, u16 *, 0x9E);
    M2C_FIELD(D_8007AFF8, u16 *, 0x9A) = (u16) (M2C_FIELD(D_8007AFF8, u16 *, 0x9A) + 1);
    M2C_FIELD(D_8007AFF8, u16 *, 0xA2) = (u16) M2C_FIELD(((temp_v1 * 6) + &D_80036270), u16 *, 4);
    switch (temp_a1) {
    case 0:
        if (M2C_FIELD(D_8007AFF8, f32 *, 0xC0) != 0.0f) {
            M2C_FIELD(D_8007AFF8, u16 *, 0xA0) = 0x61U;
        }
        var_v1 = (s16) M2C_FIELD(D_8007AFF8, u16 *, 0xA0);
        if (var_v1 == 0x61) {
            M2C_FIELD(D_8007AFF8, u16 *, 0xA0) = (u16) D_8007B240;
            var_v1 = (s16) M2C_FIELD(D_8007AFF8, u16 *, 0xA0);
        }
        if (var_v1 == 0x60) {
            M2C_FIELD(D_8007AFF8, u16 *, 0xA0) = (u16) D_8007B244;
        }
        if ((s16) M2C_FIELD(D_8007AFF8, u16 *, 0xA0) == 0x62) {
            temp_v0_2 = func_80113AD0() % 3;
            M2C_FIELD(D_8007AFF8, u16 *, 0xA0) = temp_v0_2;
            if ((s16) temp_v0_2 >= 3) {
                M2C_FIELD(D_8007AFF8, u16 *, 0xA0) = 0U;
            }
        }
        M2C_FIELD(D_8007AFF8, u16 *, 0x96) = (u16) M2C_FIELD(D_8007AFF8, u16 *, 0xA0);
        temp_v0_3 = (*(s32 *)(M2C_FIELD(D_8007AFF8, s32 *, 0xC) + ((s16) M2C_FIELD(D_8007AFF8, u16 *, 0xA0) * 2) + (M2C_FIELD(D_8007AFF8, u16 *, 0x94) * 8)) * 0x34) + D_80036944;
        M2C_FIELD(D_8007AFF8, f32 *, 0x70) = (f32) M2C_FIELD(temp_v0_3, f32 *, 4);
        M2C_FIELD(D_8007AFF8, f32 *, 0x74) = (f32) M2C_FIELD(temp_v0_3, f32 *, 8);
        M2C_FIELD(D_8007AFF8, f32 *, 0x78) = (f32) M2C_FIELD(temp_v0_3, f32 *, 0xC);
        if (((s16) M2C_FIELD(D_8007AFF8, u16 *, 0xA0) == D_8007B240) && (M2C_FIELD(D_8007AFF8, u16 *, 0x96) == D_8007B244)) {
            if ((func_8028D200(*(f32 *)0x2153D8) & 0xFF) != 1) {
                return;
            }
block_30:
            M2C_FIELD(D_8007AFF8, u16 *, 0x9E) = -1U;
            return;
        }
    default:
        return;
    case 5:
        if (M2C_FIELD(D_8007AFF8, f32 *, 0xC0) != 0.0f) {
            M2C_FIELD(D_8007AFF8, u16 *, 0x9E) = -1U;
        }
        /* fallthrough */
    case 1:
    case 2:
    case 3:
        func_8028CD34(D_8007AFF8, temp_a1, &D_80036270, &D_8007AFF8);
        return;
    case 4:
        if (M2C_FIELD(D_8007AFF8, f32 *, 0xC0) != 0.0f) {
            M2C_FIELD(D_8007AFF8, u16 *, 0xA0) = 0x63U;
        }
        var_a0 = D_8007AFF8;
        if ((s16) M2C_FIELD(var_a0, u16 *, 0xA0) == 0x63) {
            M2C_FIELD(var_a0, u16 *, 0xA0) = (u16) D_8007B242;
        }
        if ((s16) M2C_FIELD(D_8007AFF8, u16 *, 0xA0) == 0x62) {
            temp_ret = func_80113AD0();
            var_a0 = (void *) ((temp_ret / 3) * 3);
            temp_v0_4 = (s32)temp_ret - (s32)var_a0;
            M2C_FIELD(D_8007AFF8, u16 *, 0xA0) = temp_v0_4;
            if ((s16) temp_v0_4 >= 3) {
                M2C_FIELD(D_8007AFF8, u16 *, 0xA0) = 0U;
            }
        }
        func_8028CD34(var_a0);
        temp_v1_2 = M2C_FIELD(D_8007AFF8, u16 *, 0xA0);
        M2C_FIELD(D_8007AFF8, u16 *, 0x94) = temp_v1_2;
        M2C_FIELD(D_8007AFF8, f32 *, 0x70) = (f32) M2C_FIELD(D_8006A4FC, f32 *, 0x24);
        M2C_FIELD(D_8007AFF8, f32 *, 0x78) = (f32) M2C_FIELD(D_8006A4FC, f32 *, 0x2C);
        M2C_FIELD(D_8007AFF8, f32 *, 0x74) = (f32) M2C_FIELD((((s16) *(s32 *)(M2C_FIELD(D_8007AFF8, s32 *, 0xC) + (M2C_FIELD(D_8007AFF8, u16 *, 0x96) * 2) + ((temp_v1_2 & 0xFFFF) * 8)) * 0x34) + D_80036944), f32 *, 8);
        if ((s16) M2C_FIELD(D_8007AFF8, u16 *, 0xA0) == D_8007B242) {
            if ((M2C_FIELD(D_8007AFF8, u16 *, 0x94) == D_8007B242) && ((func_8028D200(*(f32 *)0x2153DC) & 0xFF) == 1)) {
                goto block_30;
            }
            goto block_32;
        }
block_32:
        func_80271F88(5, 0x64);
        break;
    }
}
