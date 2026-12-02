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
s32 func_8026F8FC();                                /* extern */
s32 func_80270E5C();                            /* extern */
void *func_8027206C(s32, s32);              /* extern */
s32 func_80272100(u8);                              /* extern */
s32 func_80272260(void *);                      /* extern */
s32 func_80273BCC();                            /* extern */
void *func_80273E28();                              /* extern */
s32 func_80275B84(s32, f32);                /* extern */
s32 func_8028633C(f32);                             /* extern */
extern s32 D_800458F0;
extern void *D_8006A4FC;
extern void *D_8007AFF8;
extern u8 D_8007DC04;
extern s32 jtbl_214EF8;

struct __rows___base_jtbl_214EF8_4 { struct { s32 m0; } e[1]; };
void *func_80285D10(void) {
    f32 temp_fs0;
    u16 temp_s0;
    u8 temp_v1;
    void *var_v0;
    s32 *__base_jtbl_214EF8;

    __base_jtbl_214EF8 = &jtbl_214EF8;

    if ((D_800458F0 != 0) && (D_8007DC04 != 5)) {
        func_80273BCC();
        func_80273E28();
        var_v0 = D_8006A4FC;
        if ((*(f32 *)((s8 *)var_v0 + 0x2C)) < *(f32 *)0x214EF0) {
            (*(f32 *)((s8 *)var_v0 + 0x2C)) = *(f32 *)(f32 *)0x214EF4;
            return var_v0;
        }
        /* Duplicate return node #54. Try simplifying control flow for better match */
        return var_v0;
    }
    func_80273BCC();
    func_80270E5C();
    var_v0 = (void *) (func_8026F8FC() & 0xFF);
    if (var_v0 != NULL) {
        if ((*(u8 *)((s8 *)D_8007AFF8 + 0x38)) == 0xFF) {
            void *var_v0_a1;
            var_v0_a1 = (void *) (func_80272100((*(u8 *)((s8 *)D_8007AFF8 + 0x3B))) & 0xFF);
            if (var_v0_a1 == (void *)1) {
                return func_8027206C(0xD, 0x64);
            }
            /* Duplicate return node #54. Try simplifying control flow for better match */
            return var_v0_a1;
        }
        func_80272260(D_8007AFF8);
        temp_fs0 = (*(f32 *)((s8 *)D_8007AFF8 + 0x6C));
        func_80275B84(0x11, temp_fs0);
        temp_v1 = (*(u8 *)((s8 *)D_8007AFF8 + 0x3B));
        if (temp_v1 < 0x18U) {
            return (((struct __rows___base_jtbl_214EF8_4 *)__base_jtbl_214EF8)->e[temp_v1].m0);
        }
        temp_s0 = (*(u16 *)((s8 *)D_8007AFF8 + 0x92));
        if ((temp_s0 != 1) || (var_v0 = (void *) (func_8028633C(temp_fs0) & 0xFF), (var_v0 != temp_s0))) {
            var_v0 = func_80273E28();
        }
        /* Duplicate return node #54. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}
