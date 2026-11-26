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

s32 func_802309B8();
s32 func_80230D28();
s32 func_8023B8B8();
extern char D_8004ADE8[];
extern s32 D_80052764;
extern char D_800598A0[];

void func_802308A4(s16 arg0, s32 *arg1) {
    void *temp_s0;

    temp_s0 = (arg0 * 0x28) + D_800598A0;
    if (M2C_FIELD(temp_s0, u16 *, 0) & 1) {
        func_80230D28(temp_s0, arg1);
        *arg1 = *M2C_FIELD(temp_s0, s32 **, 8);
        M2C_FIELD(temp_s0, s32 *, 4) = (s32) D_80052764;
        return;
    }
loop_4:
    func_80230D28(temp_s0, arg1);
    func_8023B8B8(D_8004ADE8, arg0, -1, arg1, 0, ((arg0 + 0x1F4) << 8) | 3);
    if (*arg1 == 0) {
        if (!(func_802309B8() & 0xFF) || (M2C_FIELD(temp_s0, u16 *, 0) & 1)) {
            return;
        }
        goto loop_4;
    }
    M2C_FIELD(temp_s0, u16 *, 0) |= 3;
    M2C_FIELD(temp_s0, s32 *, 4) = (s32) D_80052764;
}
