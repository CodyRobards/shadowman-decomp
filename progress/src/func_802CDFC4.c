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

s32 start_motion();
s32 init_effect_channel();
s32 func_802CE040();
extern char gLevels[];
extern s32 gLevelId;
extern char gCameraMotion[];
extern char gCamera[];
extern s32 D_8007BD90;

void func_802CDFC4(void) {
    char *__base_D_209890;
    if (D_8007BD90 != 0) {
        D_8007BD90 = 0;
        init_effect_channel(1, 0);
        __base_D_209890 = gLevels;
        if (M2C_FIELD(((gLevelId * 0x34) + __base_D_209890), s16 *, 8) == 0) {
            start_motion(gCamera, gCameraMotion, 0xCB, 0xA, 0x28, 1);
        } else {
            start_motion(gCamera, gCameraMotion, 0xD1, 0xA, 0x28, 1);
        }
    }
}

