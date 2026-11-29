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

extern f32 D_8002D200;
extern f32 D_8002D204;
s32 func_8021FB8C();

void func_8022A7EC(s32 arg0, void *arg1, s16 arg2) {
    u32 var_v1;
    u8 var_t1;
    void *temp_t0;
    
    if (arg1 != NULL) {
        do {
            temp_t0 = M2C_FIELD(arg1, void **, 0xC);
            if (M2C_FIELD(temp_t0, s32 *, 0x10) != 0) {
                if (M2C_FIELD(arg1, u16 *, 4) & 1) {
                    var_v1 = (u32) (0x140 - M2C_FIELD(temp_t0, s16 *, 6)) >> 1;
                } else {
                    var_v1 = (u32) M2C_FIELD(arg1, u16 *, 0);
                }
                var_t1 = M2C_FIELD(arg1, u8 *, 9);
                if (arg2 != 0) {
                    if (var_t1 > arg2) { var_t1 -= arg2; } else { var_t1 = 0; }
                }
                if (M2C_FIELD(temp_t0, u16 *, 0xE) & 1) {

                }
                func_8021FB8C((s16) (s32) ((f32) (s16) var_v1 * D_8002D200), (s16) (s32) ((f32) (s16) M2C_FIELD(arg1, u16 *, 2) * D_8002D204), (s16) (s32) ((f32) M2C_FIELD(temp_t0, s16 *, 6) * D_8002D200), (s16) (s32) ((f32) M2C_FIELD(temp_t0, s16 *, 8) * D_8002D204), (s32) M2C_FIELD(temp_t0, u16 *, 0xA), (s32) M2C_FIELD(temp_t0, u16 *, 0xC), (s32) M2C_FIELD(arg1, u8 *, 6), (s32) M2C_FIELD(arg1, u8 *, 7), (s32) M2C_FIELD(arg1, u8 *, 8), var_t1 & 0xFF, 0, 0, 0, 0);
            }
            arg1 = M2C_FIELD(arg1, void **, 0x10);
        } while (arg1 != NULL);
    }
}
