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

M2C_UNK update_camera_axis_speeds_from_input();                            /* extern */
s32 update_ground_contact_motion();                                /* extern */
M2C_UNK check_contact_vertices_for_camera_motion();                            /* extern */
M2C_UNK update_camera_underwater_motion();                            /* extern */
extern M2C_UNK gContacts;
extern s32 gGroundContactState;

/**
 * Per-frame camera-motion dispatch based on ground contacts: when the contact table is live (first
 * entry set and the flag at gContacts+0x16 set) and either update_ground_contact_motion reports no
 * contact motion or gGroundContactState is 2, it checks the contact vertices for camera motion; the
 * input-axis speeds and underwater motion then still run. When ground-contact motion is active in
 * another state it does nothing, leaving that motion in charge.
 */
void dispatch_camera_contact_motion(void) {
    if ((M2C_FIELD(&gContacts, s32 *, 0) != 0) && (M2C_FIELD(&gContacts, s16 *, 0x16) != 0)) {
        if ((update_ground_contact_motion() == 0) || (gGroundContactState == 2)) {
            check_contact_vertices_for_camera_motion();
            goto block_5;
        }
    } else {
block_5:
        update_camera_axis_speeds_from_input();
        update_camera_underwater_motion();
    }
}

