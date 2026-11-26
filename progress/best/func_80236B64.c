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

extern char D_80061A20[];
extern u32 D_80069720;

void func_80236B64(void *arg0) {
    char *var_t4;
    f32 temp_fv0f;
    s32 var_t0;
    s32 var_t3;
    s8 var_a3;
    s8 var_t1;
    u16 temp_t3;
    void **var_t2;
    void *temp_a1;
    void *temp_v0;
    void *temp_v1;
    void *temp_v1_2;

    var_t4 = M2C_FIELD(arg0, f32 **, 0x34);
    temp_t3 = M2C_FIELD(arg0, u16 *, 2);
    if (var_t4 != NULL) {
        var_t3 = temp_t3 - 1;
        if ((temp_t3 != 0) && (var_t3 != -1)) {
            var_t2 = var_t4 + 4;
loop_4:
            temp_fv0f = *(f32 *)var_t4 * M2C_FIELD(arg0, f32 *, 0x18);
            if ((u32) D_80069720 < 0xFA0U) {
                temp_a1 = *var_t2;
                if (M2C_FIELD(temp_a1, u8 *, 3) == 0) {
                    temp_v1 = (D_80069720 * 8) + D_80061A20;
                    M2C_FIELD(temp_v1, s32 **, 0) = temp_a1;
                    M2C_FIELD(temp_v1, s32 *, 4) = (s32) M2C_FIELD(*var_t2, s32 *, 4);
                    D_80069720 += 1;
                    M2C_FIELD(*var_t2, u8 *, 3) = 1U;
                }
                temp_v1_2 = *var_t2;
                var_a3 = (s32) (temp_fv0f * (f32) M2C_FIELD(arg0, u8 *, 0x1C)) + (u8) M2C_FIELD(temp_v1_2, s32 *, 4);
                var_t0 = (s32) (temp_fv0f * (f32) M2C_FIELD(arg0, u8 *, 0x1D)) + M2C_FIELD(temp_v1_2, u8 *, 5);
                var_t1 = (s32) (temp_fv0f * (f32) M2C_FIELD(arg0, u8 *, 0x1E)) + M2C_FIELD(temp_v1_2, u8 *, 6);
                if (var_a3 < 0) {
                    var_a3 = 0;
                } else if (var_a3 >= 0x100) {
                    var_a3 = -1;
                }
                if (var_t0 < 0) {
                    var_t0 = 0;
                } else if (var_t0 >= 0x100) {
                    var_t0 = 0xFF;
                }
                if (var_t1 < 0) {
                    var_t1 = 0;
                } else if (var_t1 >= 0x100) {
                    var_t1 = -1;
                }
                var_t4 += 8;
                M2C_FIELD(*var_t2, s32 *, 4) = var_a3;
                var_t3 -= 1;
                M2C_FIELD(*var_t2, u8 *, 5) = (u8) var_t0;
                temp_v0 = *var_t2;
                var_t2 += 8;
                M2C_FIELD(temp_v0, s8 *, 6) = var_t1;
                if (var_t3 != -1) {
                    goto loop_4;
                }
            }
        }
    }
}
