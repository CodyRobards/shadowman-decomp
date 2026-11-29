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

extern float D_8005EA30;
extern float D_8005EA34;
extern float D_8005EA38;
s32 func_80231C20();
s32 func_80231D44(f32, f32, s32, void *);           /* extern */
s32 func_802D0B28();
extern s32 D_8002D2B4;
extern void *D_8005E9F0;
extern s32 D_8005EA14;
extern void *D_8005EA2C;
extern s32 D_80074CF8;

void func_80260F00(void) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp24;
    char *var_s3;
    char *var_s2;
    char *var_v1;
    char *var_v1_2;
    s32 var_a0;
    s32 var_a1;
    
    s32 var_s1;
    s32 var_s4;
    void *var_s0;

    var_s1 = 0;
    func_802D0B28(D_8005EA14, D_8002D2B4, 0);
    var_s3 = (*(s16 **)((s8 *)D_8005E9F0 + 0xC));
    var_s4 = 0;
    if ((*(s16 *)((s8 *)D_8005E9F0 + 0x22)) > 0) {
        var_s0 = var_s3 + 2;
        var_s2 = &D_80074CF8;
        do {
            if (*(s16 *)var_s3 == 5) {
                if (func_80231D44((*(f32 *)((s8 *)D_8005EA2C + 0)), (*(f32 *)((s8 *)D_8005EA2C + 4)), (*(s32 *)((s8 *)D_8005EA2C + 8)), var_s3 + 4) != 0) {
                    var_a1 = 0;
                    var_a0 = 0;
                    if (var_a0 < var_s1) {
                        var_v1 = &D_80074CF8;
                        do {
                          if (*(s32 *)var_v1 == (*(s16 *)((s8 *)var_s0 + 0))) {
                              var_a1 = 1;
                          }
                            var_a0++, var_v1 += 4;
                        } while (var_a0 < var_s1);
                    }
                    if (var_a1 == 0) {
do {
                        var_s1 += 1;
                        *(s32 *)var_s2 = (s32) (*(s16 *)((s8 *)var_s0 + 0));
                        var_s2 += 4;
} while (0);
}
                } else {
                    sp14 = (*(f32 *)((s8 *)var_s0 + 6)) - D_8005EA30;
                                    sp18 = (*(f32 *)((s8 *)var_s0 + 0xA)) - D_8005EA34;
                                    sp1C = (*(f32 *)((s8 *)var_s0 + 0xE)) - D_8005EA34;
                                    sp20 = (*(f32 *)((s8 *)var_s0 + 0x12)) - D_8005EA38;
                                    sp24 = (*(f32 *)((s8 *)var_s0 + 0x16)) - D_8005EA38;
                                    sp10 = (*(f32 *)((s8 *)var_s0 + 2)) - D_8005EA30;
                                    var_a0 = 0; if (func_80231C20(&sp10, 0xF) != -1) {
                                        var_a1 = 0;
                                        if (var_a0 < var_s1) {
                                            var_v1_2 = &D_80074CF8;
                                            do { {
                                                if (*(s32 *)var_v1_2 == (*(s16 *)((s8 *)var_s0 + 0))) {
                                                    var_a1 = 1;
                                                }
                                                var_a0 += 1;
                                                var_v1_2 += 4;
                                            }
                    } while (var_a0 < var_s1);
                                        }
                                        if (var_a1 == 0) {
                                            var_s1 += 1;
                                            *(s32 *)var_s2 = (s32) (*(s16 *)((s8 *)var_s0 + 0));
                                            var_s2 += 4;
                                        }
                                    }
                }
            }
            var_s0 += 0x1C;
            var_s3 += 0x1C;
            var_s4 += 1;
        } while (var_s4 < (*(s16 *)((s8 *)D_8005E9F0 + 0x22)));
    }
    (&D_80074CF8)[var_s1] = -1;
}
