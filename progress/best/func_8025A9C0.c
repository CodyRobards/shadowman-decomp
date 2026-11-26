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

M2C_UNK func_8023B714(void *, void *, void *);      /* extern */
M2C_UNK func_802601F4(M2C_UNK);                     /* extern */
M2C_UNK func_8026E26C(s32);                         /* extern */
s32 func_8026E2F4(s32);                             /* extern */
extern M2C_UNK D_8002DBD0;
extern s16 D_80075F60;
extern s16 D_80075F62;

void func_8025A9C0(void *arg0) {
    s16 temp_a0;
    s32 temp_v1;
    void *temp_s0;
    void *temp_s1;

    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s1 = M2C_FIELD(temp_s0, M2C_UNK **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s1, s32 *, 0);
    if (temp_v1 != 0) {
        if (temp_v1 != 1) {
            return;
        }
        temp_a0 = M2C_FIELD(temp_s0, s16 *, 0x7A);
        if (temp_a0 == temp_v1) {
            M2C_FIELD(temp_s0, u16 *, 0x7E) = (u16) (M2C_FIELD(temp_s0, u16 *, 0x7E) & 0xFBFF);
            M2C_FIELD(temp_s1, s32 *, 0) = 2;
            M2C_FIELD(temp_s0, s16 *, 0x7A) = 0;
            if (M2C_FIELD(&D_8002DBD0, s32 *, 4) == temp_a0) {
                func_802601F4(1);
                D_80075F60 = -1;
            } else if (M2C_FIELD(&D_8002DBD0, s32 *, 0x14) == temp_a0) {
                func_802601F4(1);
                D_80075F62 = -1;
            }
            func_8026E26C(M2C_FIELD(temp_s1, s32 *, 4) + 0x72);
        }
        return;
    }
    M2C_FIELD(temp_s1, s32 *, 4) = (s32) M2C_FIELD(temp_s0, s16 *, 0x7A);
    M2C_FIELD(temp_s0, s16 *, 0x7A) = 0;
    func_8023B714(temp_s0 + 0x18, temp_s0 + 0x34, temp_s0 + 0x24);
    if (func_8026E2F4(M2C_FIELD(temp_s1, s32 *, 4) + 0x72) != 0) {
        M2C_FIELD(temp_s0, u16 *, 0x7E) = (u16) (M2C_FIELD(temp_s0, u16 *, 0x7E) & 0xFBFF);
        M2C_FIELD(temp_s1, s32 *, 0) = 2;
        return;
    }
    M2C_FIELD(temp_s0, u16 *, 0x78) = (u16) (M2C_FIELD(temp_s0, u16 *, 0x78) | 1);
    M2C_FIELD(temp_s1, s32 *, 0) = 1;
}
