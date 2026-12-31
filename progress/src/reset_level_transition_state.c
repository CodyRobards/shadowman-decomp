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

M2C_UNK debug_trace_stub(M2C_UNK *);                   /* extern */
extern M2C_UNK D_20A16C;
extern s32 gCameraSnapFrames;
extern s8 D_80030E58;
extern s8 gPendingShotEffectFlag;
extern s32 gOverlayEffectAngle;
extern s32 gNextLevelId;
extern s32 gLevelTransitionDelayFrames;
extern s8 gLevelTransitionStage;
extern M2C_UNK gCameraEffectSounds;
extern s8 D_8007DB7B;

/**
 * Resets the level-transition/effect state when a level starts: calls the empty hook on the ROM object
 * at 0x20A16C, sets the overlay effect angle to 1 and camera snap frames to 5, restarts the level
 * transition (delay 0x20 frames, stage 0, next level -1), and clears the transition/shot-effect flags
 * and the first two words of the camera-effect sound state.
 */
void reset_level_transition_state(void) {
    debug_trace_stub(&D_20A16C);
    gOverlayEffectAngle = 1;
    gCameraSnapFrames = 5;
    gLevelTransitionDelayFrames = 0x20;
    gLevelTransitionStage = 0;
    gNextLevelId = -1;
    D_8007DB7B = 0;
    M2C_FIELD(&gCameraEffectSounds, s32 *, 0) = 0;
    M2C_FIELD(&gCameraEffectSounds, s32 *, 4) = 0;
    D_80030E58 = 0;
    gPendingShotEffectFlag = 0;
}

