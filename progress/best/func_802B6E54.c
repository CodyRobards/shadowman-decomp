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
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

/* the jump table's data is not in the project: the switch below is cut where its jump was and its cases are not drafted (import the table's bytes, e.g. memory_regions.json for an overlay, and regenerate) */
extern u8 D_8004DF50[];
extern s32 *D_8005E90C;
extern u8 D_8006A510[];
extern s32 *jtbl_216B50;

s32 *func_802B6E54(s32 arg0) {
    u8 *base_D_8006A510;
    s32 *var_v0;
    u16 var_v1;
    u8 var_a1;
    void *temp_a2;
    int temp;
    base_D_8006A510 = D_8006A510;

    var_a1 = 0;
    if ((*(s32 *)(base_D_8006A510 + 0x78)) != 0) {
        var_a1 = *((*(u8 *)((s8 *)(*(s32 **)(base_D_8006A510 + 0x90)) + 2)) + D_8004DF50);
        if ((*(s32 **)(base_D_8006A510 + 0x98)) != NULL) {
            temp = var_a1 - 1;
            var_v1 = temp;
            if ((*(s32 *)((s8 *)(*(s32 **)(base_D_8006A510 + 0x98)) + 0x18)) == 2) {
                do { temp_a2 = (*(s32 **)((s8 *)(*(s32 **)(base_D_8006A510 + 0x98)) + 0xC)); } while (0);
                var_v0 = &D_8005E90C;
                if ((*(s32 *)((s8 *)temp_a2 + 0x20)) == 0) {
                    var_v1 = var_a1 - 1;
                    if ((*(s32 *)((s8 *)(*(s32 **)((s8 *)(*(s32 **)(base_D_8006A510 + 0x98)) + 8)) + 0x80)) != D_8005E90C) {
                        var_a1 = (*(u8 *)((s8 *)temp_a2 + 0x28));
                        goto block_6;
                    }
                    goto block_7;
                }
                /* Duplicate return node #11. Try simplifying control flow for better match */
                return var_v0;
            }
            goto block_7;
        }
    }
block_6:
    var_v1 = var_a1 - 1;
block_7:
    var_v0 = &jtbl_216B50;
    if (var_v1 < 0x12U) {
        return (&jtbl_216B50)[var_v1];
    }
    return var_v0;
}
