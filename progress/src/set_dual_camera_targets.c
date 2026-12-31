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

extern M2C_UNK gMode4CameraPositionPlayer;
extern M2C_UNK gMode4CameraTargetPlayer;

/**
 * Sets up both mode-4 camera anim players from a camera script command: gives the
 * position player (gMode4CameraPositionPlayer) and the look-at target player
 * (gMode4CameraTargetPlayer) their animation track (+0x14, passed as an s32),
 * playback rate (+0x10, its float bits passed as an s32) and start time (+0xC).
 * update_camera_mode4 advances both players each frame.
 */
void set_dual_camera_targets(s32 positionTrack, s32 targetTrack, s32 positionRate, s32 targetRate, f32 positionTime, f32 targetTime) {
    M2C_UNK *positionPlayer;
    M2C_UNK *targetPlayer;
    positionPlayer = &gMode4CameraPositionPlayer;
    M2C_FIELD(positionPlayer, s32 *, 0x14) = positionTrack;
    M2C_FIELD(positionPlayer, s32 *, 0x10) = positionRate;
    targetPlayer = &gMode4CameraTargetPlayer;
    M2C_FIELD(targetPlayer, s32 *, 0x14) = targetTrack;
    M2C_FIELD(targetPlayer, s32 *, 0x10) = targetRate;
    M2C_FIELD(positionPlayer, f32 *, 0xC) = positionTime;
    M2C_FIELD(targetPlayer, f32 *, 0xC) = targetTime;
}
