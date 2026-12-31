/**
 * Empty no-op callback (jr ra; nop) in the camera/object code, between get_object_longest_edge_yaw and
 * restore_camera_slot_counter_if_over_limit. It has no direct callers, so it is reached through a
 * pointer or table as an unused callback slot.
 */
void noop_camera_callback_stub(void) {}

