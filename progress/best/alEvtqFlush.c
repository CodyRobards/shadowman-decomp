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

void alLink(void *, void **); /* matched callee */
void alUnlink(void *); /* matched callee */
s32 set_interrupt_mask(s32);                        /* extern */

void alEvtqFlush(void **arg0) {
    M2C_UNK *temp_s0;
    M2C_UNK *var_s1;
    s32 temp_s3;

    var_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s3 = set_interrupt_mask(1);
    if (var_s1 != NULL) {
        do {
            temp_s0 = *var_s1;
            alUnlink(var_s1);
            alLink(var_s1, arg0);
            var_s1 = temp_s0;
        } while (var_s1 != NULL);
    }
    set_interrupt_mask(temp_s3);
}
