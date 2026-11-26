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

extern unsigned char D_8007DB9B;
extern unsigned char D_8007DB83;
s32 func_8029F6F8();
extern s32 D_8002D2B4;
extern char D_80036BE8[];
extern s32 D_80074CF8;
extern void *D_8007BAF4;
extern s32 D_8007BB20;
extern char D_8007DB78[];

void func_8029FC10(void) {
    s16 temp_v1;
    char *var_v1;
    s32 temp_v0;
    s32 var_a1;
    void *temp_s0;
    void *var_a0;

    var_a0 = D_8007BAF4;
    D_8007BB20 = 0;
    if (var_a0 != NULL) {
        do {
            temp_v0 = M2C_FIELD(var_a0, s32 *, 0x48);
            temp_s0 = M2C_FIELD(var_a0, s32 **, 0x3C);
            if ((temp_v0 != 0) && (temp_v0 == D_80036BE8)) {
                temp_v1 = M2C_FIELD(var_a0, s16 *, 0x70);
                var_a1 = 1;
                if (temp_v1 != -1) {
                    if (temp_v1 != D_8002D2B4) {
                        var_a1 = 0;
                        if (D_80074CF8 != -1) {
                            var_v1 = &D_80074CF8;
loop_8:
                            var_v1 += 4;
                            if (*(s32 *)var_v1 == temp_v1) {
                                var_a1 = 1;
                            } else if (*(s32 *)var_v1 != -1) {
                                goto loop_8;
                            }
                        }
                    }
                }
                if ((var_a1 == 1) && (D_8007DB9B == 0) && (D_8007DB83 == 0)) {
                    func_8029F6F8(var_a0, var_a1);
                }
            }
            var_a0 = temp_s0;
        } while (var_a0 != NULL);
    }
}
