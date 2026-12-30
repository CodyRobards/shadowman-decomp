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

M2C_UNK start_motion(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
s32 camera_water_depth_above_first_limit();                                /* extern */
s32 camera_water_depth_above_second_limit();                                /* extern */
M2C_UNK update_camera_ground_contact();                            /* extern */
M2C_UNK update_camera_contact_motion();                            /* extern */
M2C_UNK update_camera_yaw_to_aim_target();                            /* extern */
extern s32 gInputHeld;
extern M2C_UNK gCameraMotion;
extern M2C_UNK gCamera;

/**
 * One step of a camera update mode (dispatched through a table, no direct callers): when the camera is
 * not above the first water-depth limit it starts camera motion 0x33, and when it is above the second
 * limit motion 0x23; then it updates contact motion, starts motion 0 unless held-input bits 0x28 are
 * both set or bit 0x01000000 is set, and finally updates ground contact and yaw toward the aim target.
 */
void update_camera_water_input_and_contacts(void) {
    if (camera_water_depth_above_first_limit() == 0) {
        start_motion(&gCamera, &gCameraMotion, 0x33, 0xA, 0x2D, 2);
    }
    if (camera_water_depth_above_second_limit() != 0) {
        start_motion(&gCamera, &gCameraMotion, 0x23, 0xA, 0x2D, 2);
    }
    update_camera_contact_motion();
    if (((gInputHeld & 0x28) != 0x28) && !(gInputHeld & 0x01000000)) {
        start_motion(&gCamera, &gCameraMotion, 0, 0xA, 0x28, 2);
    }
    update_camera_ground_contact();
    update_camera_yaw_to_aim_target();
}

