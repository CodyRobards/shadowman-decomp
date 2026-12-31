/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

s32 play_sound();
s32 call_effect_channel_handler();
extern u16 gCameraMotionMode;
extern char gCameraPos[];

/**
 * Called when a waiting parent effect first sees the camera nearby: unless camera motion mode bit 4 is
 * set, plays sound 0xE6 at the camera position and invokes effect channel 1 with intensityScale scaled
 * by the float constant at 0x20B438. The effect argument itself is unused.
 */
void trigger_effect_activation_sound(s32 effect, f32 intensityScale) {
    if (!(gCameraMotionMode & 4)) {
        play_sound(0xE6, gCameraPos, 0);
        call_effect_channel_handler(1, (s32) (intensityScale * *(f32 *)0x20B438));
    }
}

