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

extern int D_8006A588;
extern float D_8006A568;
s32 func_8024059C();
s32 func_80240A80();
s32 func_802412CC();
s32 func_80241838();
s32 func_80241A24();
extern void *D_8005E9EC;
extern s32 D_8005E9F0;
extern void *D_80061A10;
extern char D_8006A510[];
extern s32 D_8006A5B0;
extern s32 D_8006A5B4;

s32 func_80240418(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    char *__base_D_8006A510;
    void *p8005E9EC;
    s32 var_v0;
    u8 temp_s3;
    void *temp_a1;

    p8005E9EC = D_8005E9EC;
    temp_a1 = M2C_FIELD(p8005E9EC, void **, 0x64);
    D_8006A588 = 0;
    D_80061A10 = temp_a1;
    do {
        p8005E9EC = D_8005E9EC;
        D_8005E9F0 = M2C_FIELD(p8005E9EC, s32 *, 0x6C);
    } while (0);
    if (temp_a1 != NULL) {
        temp_s3 = M2C_FIELD(temp_a1, u8 *, 0x3E);
        var_v0 = 0;
        if (temp_s3 == 2) {
            if (arg3 & 1) {
                char *__base_D_8006A510_a1;
                D_8006A5B4 = 1;
                __base_D_8006A510_a1 = D_8006A510;
                func_80241838(arg0, arg1, arg2, __base_D_8006A510_a1);
                if (*((f32 *) (__base_D_8006A510_a1 + 0x58)) != 0.0f) {
                    D_8006A5B0 = 1;
                    func_80240A80(0);
                    func_80241A24(__base_D_8006A510_a1);
                    if ((D_8006A588 != 1) && (arg3 & 2)) {
                        D_8006A5B4 = (s32) temp_s3;
                        func_8024059C(arg0, arg1, arg2, __base_D_8006A510_a1);
                        D_8006A5B0 = 1;
                        goto block_11;
                    }
                    goto block_12;
                }
                /* Duplicate return node #13. Try simplifying control flow for better match */
                return var_v0;
            }
            if (arg3 & 2) {
                func_8024059C(arg0, arg1, arg2, __base_D_8006A510);
                if (*((f32 *) (__base_D_8006A510 + 0x58)) == 0.0f) {
                    goto block_9;
                }
                D_8006A5B0 = 1;
block_11:
                func_802412CC();
                goto block_12;
            }
block_12:
            var_v0 = D_8006A588;
            /* Duplicate return node #13. Try simplifying control flow for better match */
            return var_v0;
        }
        return var_v0;
    }
block_9:
    return 0;
}
