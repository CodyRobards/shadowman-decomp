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
M2C_UNK pan_camera_with_stick(f32);                         /* extern */
M2C_UNK try_snap_camera_yaw_to_target();                            /* extern */
M2C_UNK update_camera_contact_motion();                            /* extern */
extern s32 gInputHeld;
extern M2C_UNK gCameraMotion;
extern M2C_UNK gCamera;

/**
 * Per-frame camera input dispatcher. Held buttons 0x24/0x28 (or bits 0x800000/0x1000000) start motions
 * 0xAB/0xAA; the water-depth helpers then select motion 4 when the surface height is at/below the
 * first limit, or 0x23 above the second. It then snaps yaw to its target, updates contact motion,
 * starts idle motion 0 when button bit 0 is clear, pans the camera with the stick using the ROM
 * pan-speed scale at 0x218500, and updates ground contact.
 */
void dispatch_camera_input_motions(void) {
    if (((gInputHeld & 0x24) == 0x24) || (gInputHeld & 0x800000)) {
        start_motion(&gCamera, &gCameraMotion, 0xAB, 0xA, 0x2D, 2);
    }
    if (((gInputHeld & 0x28) == 0x28) || (gInputHeld & 0x01000000)) {
        start_motion(&gCamera, &gCameraMotion, 0xAA, 0xA, 0x2D, 2);
    }
    if (camera_water_depth_above_first_limit() == 0) {
        start_motion(&gCamera, &gCameraMotion, 4, 0xA, 0x2D, 2);
    }
    if (camera_water_depth_above_second_limit() != 0) {
        start_motion(&gCamera, &gCameraMotion, 0x23, 0xA, 0x2D, 2);
    }
    try_snap_camera_yaw_to_target();
    update_camera_contact_motion();
    if (!(gInputHeld & 1)) {
        start_motion(&gCamera, &gCameraMotion, 0, 0xA, 0x28, 2);
    }
    pan_camera_with_stick(*(f32 *)0x218500);
    update_camera_ground_contact();
}

