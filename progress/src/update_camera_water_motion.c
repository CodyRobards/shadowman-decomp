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
 * Chooses the camera's slot-2 motion from the water depth each frame: motion 0x32 when the camera is
 * not past the first depth limit, motion 0x23 when past the second limit, then updates the contact
 * motion. Unless both held-input bits 0x24 are down and bit 0x800000 is clear it also resets the
 * motion to 0, and finally runs ground-contact handling and aim-yaw tracking. The neighbouring
 * update_camera_water_input_and_contacts is the same dispatcher with motion 0x33 and masks 0x28/0x01000000.
 */
void update_camera_water_motion(void) {
    if (camera_water_depth_above_first_limit() == 0) {
        start_motion(&gCamera, &gCameraMotion, 0x32, 0xA, 0x2D, 2);
    }
    if (camera_water_depth_above_second_limit() != 0) {
        start_motion(&gCamera, &gCameraMotion, 0x23, 0xA, 0x2D, 2);
    }
    update_camera_contact_motion();
    if (((gInputHeld & 0x24) != 0x24) && !(gInputHeld & 0x800000)) {
        start_motion(&gCamera, &gCameraMotion, 0, 0xA, 0x28, 2);
    }
    update_camera_ground_contact();
    update_camera_yaw_to_aim_target();
}

