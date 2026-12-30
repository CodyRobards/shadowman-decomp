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
M2C_UNK update_camera_idle_motion();                            /* extern */
M2C_UNK pan_camera_with_stick(f32);                         /* extern */
M2C_UNK update_camera_contact_motion();                            /* extern */
extern s32 gInputHeld;
extern M2C_UNK gCameraMotion;
extern M2C_UNK gCamera;

/**
 * Per-frame camera update (called through a table): picks the slot-2 camera motion from the held input
 * bits (motion 0xA2 when bits 0x04 and 0x20 are both held or bit 0x800000 is held; motion 0xA3 when
 * bits 0x08 and 0x20 are both held or bit 0x01000000 is held) and from the camera's water depth
 * (motion 4 at or below the first depth limit, motion 0x25 above the second). It then runs the camera
 * contact-motion update, the idle/default motion selection, stick panning and the ground-contact
 * update.
 */
void update_camera_motion_and_contacts(void) {
    if (((gInputHeld & 0x24) == 0x24) || (gInputHeld & 0x800000)) {
        start_motion(&gCamera, &gCameraMotion, 0xA2, 0xA, 0x2D, 2);
    }
    if (((gInputHeld & 0x28) == 0x28) || (gInputHeld & 0x01000000)) {
        start_motion(&gCamera, &gCameraMotion, 0xA3, 0xA, 0x2D, 2);
    }
    if (camera_water_depth_above_first_limit() == 0) {
        start_motion(&gCamera, &gCameraMotion, 4, 0xA, 0x2D, 2);
    }
    if (camera_water_depth_above_second_limit() != 0) {
        start_motion(&gCamera, &gCameraMotion, 0x25, 0xA, 0x2D, 2);
    }
    update_camera_contact_motion();
    update_camera_idle_motion();
    pan_camera_with_stick(*(f32 *)0x218504);
    update_camera_ground_contact();
}

