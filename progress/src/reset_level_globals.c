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

extern signed char gAimYawLimits;
extern signed char D_8007AFE1;
extern signed char D_8007AFE0;
extern float gAimYawNearLimit;
extern s32 D_800311F4;
extern s16 D_800311F8;
extern s16 D_800311FA;
extern s32 gNodeSearchGoal;
extern s32 gPendingNodeGoal;
extern s32 D_80031204;
extern s32 D_80031208;
extern s32 D_8003120C;
extern s8 D_80031210;
extern f32 D_8007AF80;
extern s32 D_8007AF88;
extern s16 D_8007AF8C;
extern s32 D_8007AF90;
extern s32 D_8007AF94;
extern s32 D_8007AF9C;
extern s8 D_8007AFA4;
extern s8 D_8007AFBC;
extern s8 D_8007AFE2;
extern f32 gStepHeight;
extern s16 gLastValidCameraGoalNode;
extern s32 D_8007B000;
extern f32 gAimYawFarLimit;
extern s16 D_8007B0A0;

/**
 * Resets level-load global state, called from load_level: clears the
 * node-search goal (gNodeSearchGoal/gPendingNodeGoal to -1, so the next
 * walker/camera goal search starts fresh), zeroes the misc counters in
 * the 0x800311F4 and 0x8007AF80 clusters, re-enables the aim/area-entry
 * flag bytes, and restores the four float tuning defaults (aim far
 * limit, step height, and the two unnamed floats at 0x8007B00C and
 * 0x8007AF80) from ROM constants at 0x214268..0x214274.
 */
void reset_level_globals(void) {
    D_800311F4 = -1;
    D_800311FA = 0;
    gNodeSearchGoal = -1;
    D_8007AF8C = 0;
    gPendingNodeGoal = -1;
    D_80031204 = 1;
    gLastValidCameraGoalNode = 0;
    D_8007B000 = 0;
    D_8007AF94 = 0;
    D_8007AF90 = 0;
    D_8007AF9C = 0;
    D_8007AF88 = 2;
    gAimYawLimits = 1;
    D_8007AFA4 = 1;
    D_8007AFBC = 1;
    D_8007AFE2 = 1;
    D_8007AFE1 = 1;
    D_8007AFE0 = 0;
    D_80031210 = 0;
    D_8003120C = 0xA;
    D_800311F8 = 0;
    D_8007B0A0 = 0;
    D_80031208 = 0x64;
    gAimYawNearLimit = (f32) *(f32 *)0x214268;
    gAimYawFarLimit = *(f32 *)0x21426C;
    gStepHeight = *(f32 *)0x214270;
    D_8007AF80 = *(f32 *)0x214274;
}
