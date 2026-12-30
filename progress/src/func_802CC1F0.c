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

s32 func_80108AAC();
s32 func_80108B30();
s32 randomNext();
s32 play_camera_impact();
s32 get_state_value();
s32 call_effect_channel_handler();
extern char gLevels[];
extern s32 gLevelId;
extern f32 gFrameDelta;
extern s16 gCameraMotionId;
extern u16 gCameraMotionMode;
extern char gCameraPos[];
extern s32 gUnderwater;
extern u8 D_8007DB7F;

void func_802CC1F0(void) {
    char *__base_D_209890;
    s32 var_a0;
    s32 temp_ret;
    s32 temp_s0;
    s32 temp_v1;
    s32 temp;

    if (!(gCameraMotionMode & 4)) {
        if (gUnderwater != 0) {
            __base_D_209890 = gLevels;
            if (M2C_FIELD(((gLevelId * 0x34) + __base_D_209890), s16 *, 8) == 0) {
                temp_s0 = call_effect_channel_handler(2, (s32) -(gFrameDelta * *(f32 *)0x2186F0));
                if ((func_80108B30() == 0) && (get_state_value(2) < 0x1388) && (get_state_value(2) >= 0xFA1)) {
                    temp_ret = randomNext();
                    temp_v1 = temp_ret % 3;
                    if (temp_v1 != 1) {
                        if (temp_v1 < 2) {
                            var_a0 = 0x29;
                            if (temp_v1 != 0) {

                            } else {
                                goto block_15;
                            }
                        } else {
                            var_a0 = 0x2B;
                            if (temp_v1 != 2) {

                            } else {
                                goto block_15;
                            }
                        }
                    } else {
                        temp_ret = temp_ret / 3;
                        var_a0 = 0x2A;
block_15:
                        func_80108AAC(var_a0, 0x3F, 0x7FFF);
                    }
                }
                if ((temp_s0 == 0) && (D_8007DB7F == 0) && (gCameraMotionId != 0x66)) {
                    play_camera_impact(gCameraPos, 0xA, -1);
                }
            }
        } else {
            call_effect_channel_handler(2, (s32) (gFrameDelta * *(f32 *)0x2186F4));
        }
    }
}

