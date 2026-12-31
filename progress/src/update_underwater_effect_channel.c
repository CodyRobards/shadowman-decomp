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

s32 queue_sound();
s32 sound_effect_suppression_active();
s32 random_next();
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

/**
 * Ticks effect channel 2 once per frame, just after update_water_effects sets gUnderwater: submerged
 * in a kind-0 level it drains the channel by the frame delta and, while the channel value sits in the
 * mid-range window, plays a random gurgling sound (ids 0x29-0x2B via queue_sound), firing the
 * underwater camera impact when the channel reports finished; above water it refills the channel
 * instead. Called from the per-frame camera update and from camera setup.
 */
void update_underwater_effect_channel(void) {
    char *levelBase;
    s32 soundId;
    s32 randomValue;
    s32 channelResult;
    s32 randomPick;
    s32 temp;

    if (!(gCameraMotionMode & 4)) {
        if (gUnderwater != 0) {
            levelBase = gLevels;
            if (M2C_FIELD(((gLevelId * 0x34) + levelBase), s16 *, 8) == 0) {
                channelResult = call_effect_channel_handler(2, (s32) -(gFrameDelta * *(f32 *)0x2186F0));
                if ((sound_effect_suppression_active() == 0) && (get_state_value(2) < 0x1388) && (get_state_value(2) >= 0xFA1)) {
                    randomValue = random_next();
                    randomPick = randomValue % 3;
                    if (randomPick != 1) {
                        if (randomPick < 2) {
                            soundId = 0x29;
                            if (randomPick != 0) {

                            } else {
                                goto block_15;
                            }
                        } else {
                            soundId = 0x2B;
                            if (randomPick != 2) {

                            } else {
                                goto block_15;
                            }
                        }
                    } else {
                        randomValue = randomValue / 3;
                        soundId = 0x2A;
block_15:
                        queue_sound(soundId, 0x3F, 0x7FFF);
                    }
                }
                if ((channelResult == 0) && (D_8007DB7F == 0) && (gCameraMotionId != 0x66)) {
                    play_camera_impact(gCameraPos, 0xA, -1);
                }
            }
        } else {
            call_effect_channel_handler(2, (s32) (gFrameDelta * *(f32 *)0x2186F4));
        }
    }
}

