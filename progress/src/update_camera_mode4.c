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

M2C_UNK calc_angles_to_target(M2C_UNK *, M2C_UNK *, s32);   /* extern */
M2C_UNK advance_anim_player(M2C_UNK *);                   /* extern */
extern M2C_UNK gMode4CameraPositionPlayer;
extern M2C_UNK gMode4CameraTargetPlayer;

/**
 * Camera mode 4 update (called with &gMode4Camera): advances the position and look-at-target anim
 * players by the frame delta, computes the pitch/yaw from the position player to the target player
 * into camera+0x18 via calc_angles_to_target and negates both angles, then copies the position player's
 * sampled position (+0/+4/+8) into the camera at +0/+4/+8.
 */
void update_camera_mode4(void *camera) {
    advance_anim_player(&gMode4CameraPositionPlayer);
    do { advance_anim_player(&gMode4CameraTargetPlayer); } while (0);
    calc_angles_to_target(&gMode4CameraPositionPlayer, &gMode4CameraTargetPlayer, camera + 0x18);
    M2C_FIELD(camera, f32 *, 0x18) = (f32) -M2C_FIELD(camera, f32 *, 0x18);
    M2C_FIELD(camera, f32 *, 0x1C) = (f32) -M2C_FIELD(camera, f32 *, 0x1C);
    M2C_FIELD(camera, f32 *, 0) = (f32) M2C_FIELD(&gMode4CameraPositionPlayer, f32 *, 0);
    M2C_FIELD(camera, f32 *, 4) = (f32) M2C_FIELD(&gMode4CameraPositionPlayer, f32 *, 4);
    M2C_FIELD(camera, f32 *, 8) = (f32) M2C_FIELD(&gMode4CameraPositionPlayer, f32 *, 8);
}

