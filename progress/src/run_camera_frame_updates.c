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

M2C_UNK update_camera_action_motion();                            /* extern */
M2C_UNK start_camera_held_motion();                            /* extern */
M2C_UNK update_camera_ground_contact();                            /* extern */
M2C_UNK pan_camera_with_stick(f32);                         /* extern */
M2C_UNK try_snap_camera_yaw_to_target();                            /* extern */
M2C_UNK update_camera_contact_motion();                            /* extern */
M2C_UNK update_camera_underwater_motion();                            /* extern */

/**
 * One frame of camera updates, in a fixed order: contact motion, action motion, stick panning (with
 * the pan-speed scale float at ROM 0x2186E8), ground contact, underwater motion, yaw snap-to-target,
 * then starting the held motion. Invoked through a table each frame.
 */
void run_camera_frame_updates(void) {
    update_camera_contact_motion();
    update_camera_action_motion();
    pan_camera_with_stick(*(f32 *)0x2186E8);
    update_camera_ground_contact();
    update_camera_underwater_motion();
    try_snap_camera_yaw_to_target();
    start_camera_held_motion();
}

