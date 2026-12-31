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

s32 is_camera_within_motion_angle_limits();                                /* extern */
s32 lookup_current_actor_slot_value(s32);                             /* extern */
s32 lookup_paired_id_value(s32);                             /* extern */

/**
 * Returns 0 unless the camera is within this motion's angle limits
 * (is_camera_within_motion_angle_limits, which reads the motion angle-target object at entry+0x10).
 * When within limits, reads the id at that object's +0x44, maps it through the paired-id table
 * (lookup_paired_id_value), and returns the matching current actor slot's value
 * (lookup_current_actor_slot_value), or 0 if no current slot matches.
 */
s32 get_camera_motion_paired_actor_value(void *entry) {
    s32 result;

    result = 0;
    if (is_camera_within_motion_angle_limits() == 1) {
        result = lookup_current_actor_slot_value(lookup_paired_id_value(M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x44)));
    }
    return result;
}

