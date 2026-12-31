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

M2C_UNK update_camera_action_motion();                            /* extern */
M2C_UNK start_camera_held_motion();                            /* extern */
M2C_UNK update_camera_ground_contact();                            /* extern */
M2C_UNK pan_camera_with_stick(f32);                         /* extern */
M2C_UNK start_camera_button_motions();                            /* extern */
M2C_UNK try_snap_camera_yaw_to_target();                            /* extern */
M2C_UNK update_camera_contact_motion();                            /* extern */
M2C_UNK update_camera_underwater_motion();                            /* extern */

/**
 * Per-frame camera-motion dispatcher (no direct callers; reached through a pointer/table; distinct
 * from update_camera_motions, which guards on inactive motion slots): runs, in order, the held-button,
 * contact, action, stick-pan (with the pan speed scale constant at ROM 0x218448), ground-contact,
 * underwater, yaw-snap-to-target and held-motion camera updates.
 */
void dispatch_camera_motion_updates(void) {
    start_camera_button_motions();
    update_camera_contact_motion();
    update_camera_action_motion();
    pan_camera_with_stick(*(f32 *)0x218448);
    update_camera_ground_contact();
    update_camera_underwater_motion();
    try_snap_camera_yaw_to_target();
    start_camera_held_motion();
}

