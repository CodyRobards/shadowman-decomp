/**
 * Empty no-op hook (jr ra; nop) called only from update_camera_main, after
 * update_camera_motion_slot_flags() and before the aim candidate counters are reset and
 * update_aim_targets() runs.
 */
void noop_after_camera_motion_flags_hook(void) {}

