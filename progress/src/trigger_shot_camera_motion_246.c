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

s32 sound_effect_suppression_active(void);
s32 func_80109DB4(s32);
void setMem(void *dst, s32 value, s32 size);
void start_motion(void *camera, void *cameraMotion, s32 motionId, s32 startFrame, s32 arg4, s32 slot);
s32 get_state_value(s32 state);
void *spawn_camera_motion_particle(void *velocity, void *offset, s32 particleType);
extern s32 gInputHeld;
extern u8 gPendingShotEffectFlag;
extern char gCameraMotionPoint9Offset[];
extern s32 gAltViewActive;
extern char gCameraMotion[];
extern s16 gCameraMotionSlot0Counter;
extern char gCamera[];
extern u8 gEffectForceActiveFlag;

/**
 * Shot camera-motion trigger (variant starting motion 0xF6 in slot 0):
 * runs when input bit 0x100 is not held, or when state 9 is inactive,
 * the slot-0 camera-motion counter has reached 0x29 and the effect
 * force-active flag is clear. It zeroes a local offset vector, and if
 * not in alt view and a shot effect is pending, clears the pending
 * flag and spawns the type-9 shot particle using that zero vector and
 * the camera-motion point-9 offset; then starts camera motion 0xF6
 * and, when state 9 is inactive and sound_effect_suppression_active() is false, calls
 * func_80109DB4(1) (an empty stub in the ROM).
 */
void trigger_shot_camera_motion_246(void) {
    char zeroOffset[0x10];

    if (!(gInputHeld & 0x100) || ((get_state_value(9) == 0) && (gCameraMotionSlot0Counter >= 0x29) && (gEffectForceActiveFlag == 0))) {
        setMem(zeroOffset, 0, 0xC);
        if ((gAltViewActive == 0) && (gPendingShotEffectFlag != 0)) {
            gPendingShotEffectFlag = 0;
            spawn_camera_motion_particle(zeroOffset, gCameraMotionPoint9Offset, 9);
        }
        start_motion(gCamera, gCameraMotion, 0xF6, 0xA, 0x46, 0);
        if ((get_state_value(9) == 0) && (sound_effect_suppression_active() == 0)) {
            func_80109DB4(1);
        }
    }
}
