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

void calc_angles_to_target(f32 *, f32 *, f32 *);
extern f32 gMode2CamPos[3];
extern f32 *gMode2CamTargetPos;

/**
 * Camera mode 2 update (called with &gMode2Camera): computes pitch/yaw from the stored mode-2 camera
 * position (gMode2CamPos, set by set_mode2_camera_position_and_target) to the stored target position pointer via
 * calc_angles_to_target into camera+0x18, negates both angles, then copies the stored position into the
 * camera at +0/+4/+8.
 */
void update_camera_mode2(void *camera) {
    calc_angles_to_target(gMode2CamPos, gMode2CamTargetPos, (f32 *)((char *)camera + 0x18));
    M2C_FIELD(camera, f32 *, 0x18) = (f32) -M2C_FIELD(camera, f32 *, 0x18);
    M2C_FIELD(camera, f32 *, 0x1C) = (f32) -M2C_FIELD(camera, f32 *, 0x1C);
    M2C_FIELD(camera, f32 *, 0) = (f32) M2C_FIELD(&gMode2CamPos, f32 *, 0);
    M2C_FIELD(camera, f32 *, 4) = (f32) M2C_FIELD(&gMode2CamPos, f32 *, 4);
    M2C_FIELD(camera, f32 *, 8) = (f32) M2C_FIELD(&gMode2CamPos, f32 *, 8);
}
