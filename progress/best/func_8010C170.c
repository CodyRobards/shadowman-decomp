/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

s16 func_8010C8C8(s32, M2C_UNK);                    /* extern */
s16 func_80274C6C(s16, s16);                        /* extern */
M2C_UNK func_8029215C(s16, M2C_UNK);                /* extern */
u32 func_8029224C();                                /* extern */
extern s32 D_800311FC;
extern s32 D_80031200;
extern s32 D_80036944;
extern s32 D_8006A4FC;

s32 func_8010C170(void *arg0, s16 arg1) {
    s16 temp_a0;
    s16 temp_v0;
    s16 temp_v0_2;
    s16 temp_v1;
    s16 temp_v1_2;
    s16 temp_v1_3;
    void *temp_v0_3;

    if (arg1 != -1) {
        if (M2C_FIELD(arg0, s16 *, 0x28) == -3) {
            temp_v0 = func_8010C8C8(D_8006A4FC + 0x24, 0x44FA0000);
            M2C_FIELD(arg0, s16 *, 0x28) = temp_v0;
            M2C_FIELD(arg0, s16 *, 0x2A) = temp_v0;
            temp_v1 = M2C_FIELD(arg0, s16 *, 0x2A);
            M2C_FIELD(arg0, f32 *, 0x30) = (f32) M2C_FIELD(((temp_v0 * 0x34) + D_80036944), f32 *, 4);
            M2C_FIELD(arg0, f32 *, 0x34) = (f32) M2C_FIELD(((temp_v1 * 0x34) + D_80036944), f32 *, 8);
            M2C_FIELD(arg0, f32 *, 0x38) = (f32) M2C_FIELD(((temp_v1 * 0x34) + D_80036944), f32 *, 0xC);
            return 1;
        }
        M2C_FIELD(arg0, s16 *, 0x2C) = arg1;
        func_8029224C();
        func_8029215C(M2C_FIELD(arg0, s16 *, 0x2C), 0x23);
        D_80031200 = -1;
        temp_v1_2 = M2C_FIELD(arg0, s16 *, 0x2C);
        temp_a0 = M2C_FIELD(arg0, s16 *, 0x28);
        D_800311FC = (s32) temp_v1_2;
        if (temp_a0 == temp_v1_2) {
            M2C_FIELD(arg0, s16 *, 0x2A) = (s16) (u16) M2C_FIELD(arg0, s16 *, 0x2C);
            temp_v1_3 = M2C_FIELD(arg0, s16 *, 0x2A);
            M2C_FIELD(arg0, f32 *, 0x30) = (f32) M2C_FIELD(((temp_v1_2 * 0x34) + D_80036944), f32 *, 4);
            M2C_FIELD(arg0, f32 *, 0x34) = (f32) M2C_FIELD(((temp_v1_3 * 0x34) + D_80036944), f32 *, 8);
            M2C_FIELD(arg0, f32 *, 0x38) = (f32) M2C_FIELD(((temp_v1_3 * 0x34) + D_80036944), f32 *, 0xC);
            return 2;
        }
        temp_v0_2 = func_80274C6C(temp_a0, temp_v1_2);
        M2C_FIELD(arg0, s16 *, 0x2A) = temp_v0_2;
        if (func_8029224C() >= (u32) temp_v0_2) {
            temp_v0_3 = (temp_v0_2 * 0x34) + D_80036944;
            M2C_FIELD(arg0, f32 *, 0x30) = (f32) M2C_FIELD(temp_v0_3, f32 *, 4);
            M2C_FIELD(arg0, f32 *, 0x34) = (f32) M2C_FIELD(temp_v0_3, f32 *, 8);
            M2C_FIELD(arg0, f32 *, 0x38) = (f32) M2C_FIELD(temp_v0_3, f32 *, 0xC);
            return 3;
        }
        /* Duplicate return node #8. Try simplifying control flow for better match */
        return 0;
    }
    return 0;
}
