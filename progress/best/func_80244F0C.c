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

M2C_UNK func_8022B090();                            /* extern */
M2C_UNK func_8022B588(M2C_UNK *);                   /* extern */
M2C_UNK func_80245614(void *);                      /* extern */
s32 func_80245684(void *);                          /* extern */
void *func_8029A6B8();                              /* extern */
M2C_UNK func_802BD3C8(f32 *, s8);                   /* extern */
extern void *D_800707A4;
extern M2C_UNK D_8007DC30;

s32 func_80244F0C(void *arg0) {
    s32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f7;
    s32 temp_s0;
    void *temp_a0;
    void *temp_v0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 8);
    if (temp_s0 == 1) {
        func_8022B588(&D_8007DC30);
        func_8022B090();
        if (func_80245684(arg0) != 0) {
            if (M2C_FIELD(arg0, s32 *, 0x38) == temp_s0) {
                if ((D_800707A4 == NULL) || (M2C_FIELD(D_800707A4, f32 *, 0x54) <= *(f32 *)0x20291C)) {
                    temp_a0 = M2C_FIELD(arg0, M2C_UNK **, 0xC);
                    sp10 = 0;
                    temp_v0 = temp_a0 + 0x34;
                    sp14 = *(f32 *)0x202920;
                    sp18 = *(f32 *)0x202924;
                    temp_f3 = M2C_FIELD(&sp10, f32 *, 4);
                    temp_f4 = M2C_FIELD(&sp10, f32 *, 8);
                    temp_f2 = (temp_f3 * M2C_FIELD(temp_v0, f32 *, 4)) + (temp_f4 * M2C_FIELD(temp_v0, f32 *, 8));
                    sp20 = temp_f2;
                    temp_f7 = (temp_f3 * M2C_FIELD(temp_v0, f32 *, 0x10)) + (temp_f4 * M2C_FIELD(temp_v0, f32 *, 0x14));
                    sp24 = temp_f7;
                    temp_f3_2 = (temp_f3 * M2C_FIELD(temp_v0, f32 *, 0x1C)) + (temp_f4 * M2C_FIELD(temp_v0, f32 *, 0x20));
                    sp28 = temp_f3_2;
                    sp20 = temp_f2 + M2C_FIELD(temp_a0, f32 *, 0x58);
                    sp24 = temp_f7 + M2C_FIELD(temp_a0, f32 *, 0x5C);
                    sp28 = temp_f3_2 + M2C_FIELD(temp_a0, f32 *, 0x60);
                    func_802BD3C8(&sp20, M2C_FIELD(temp_a0, s8 *, 0x71));
                    M2C_FIELD(arg0, s32 *, 8) = 3;
                    goto block_12;
                }
            } else {
                D_800707A4 = func_8029A6B8();
                M2C_FIELD(arg0, s32 *, 0x38) = temp_s0;
            }
        }
    } else if (temp_s0 != 0) {
        if (temp_s0 != 2) {
            if (temp_s0 != 3) {

            } else {
                func_80245614(arg0);
            }
        }
    } else {
block_12:
        M2C_FIELD(arg0, s32 *, 0x38) = 0;
    }
    return 1;
}
