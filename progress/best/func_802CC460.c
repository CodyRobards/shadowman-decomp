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

f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C(f32);                             /* extern */
M2C_UNK func_8023E724(M2C_UNK *, s32, f32 *, f32 *); /* extern */
M2C_UNK func_802978E4(f32 *, f32 *, s32);           /* extern */
extern s32 D_8005E6E8;
extern s32 D_80072BD4;
extern s32 D_80072BD8;
extern s32 D_80072C18;
extern f32 D_800754F0;
extern M2C_UNK D_80075518;
extern M2C_UNK D_80075568;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x70, 0x74, 0x78, 0x7c, 0x80, 0x84, 0x88, 0x8c, 0x98, 0x9c, 0xa0, 0xa4], gap at: 0x90. */
void func_802CC460(u32 arg0) {
    u8 sp[256];
    s32 sp44;
    s32 sp48;
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp40;
    s32 sp50;
    s32 sp54;
    s32 sp58;
    s32 sp60;
    s32 sp64;
    s32 sp68;
    f32 temp_fs0;
    f32 temp_fs0f;
    u32 temp_lo;
    u32 var_s0;
    u32 var_s1;

    var_s1 = 0;
    temp_fs0f = *(f32 *)0x218708;
    temp_fs0 = *(f32 *)0x21870C;
    temp_lo = arg0 / 3U;
    sp60 = D_80072BD4;
    sp64 = D_80072BD8;
    sp68 = D_80072C18;
    sp50 = sp60;
    sp54 = sp64;
    sp58 = sp68;
    __repair_rows: {
        sp38 = 0.0f;
        sp34 = 0.0f;
        sp30 = 0.0f;
        func_8023E724(&D_80075518, M2C_FIELD((sp + (var_s1 * 4)), s32 *, 0x50), &sp30, &sp40);
        if (((D_800754F0 + (M2C_FIELD(&D_80075568, f32 *, 0x28) - sp44)) - *(f32 *)0x218710) > 0.0f) {
            var_s0 = 0;
            if (temp_lo != 0) {
                do {
                    sp10 = sp40 + func_8022EBE8(temp_fs0f);
                    sp14 = sp44 + func_8022EBE8(temp_fs0f);
                    sp18 = sp48 + func_8022EBE8(temp_fs0f);
                    sp20 = M2C_FIELD(&D_80075568, f32 *, 0xC) * func_8022EC3C(temp_fs0);
                    sp24 = M2C_FIELD(&D_80075568, f32 *, 0x10) * func_8022EC3C(temp_fs0);
                    var_s0 += 1;
                    sp28 = M2C_FIELD(&D_80075568, f32 *, 0x14) * func_8022EC3C(temp_fs0);
                    func_802978E4(&sp10, &sp20, D_8005E6E8);
                } while (var_s0 < temp_lo);
            }
        }
        var_s1 += 1;
    }
if (var_s1 < 3U) goto __repair_rows;
}
