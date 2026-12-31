/**
 * Empty no-op callback (jr ra; nop) in the camera-motion code, between
 * noop_stub_before_camera_motion_ec_trigger and start_camera_motion_0xec_on_input_pressed. It has no
 * direct callers, so it is reached through a pointer or table as an unused callback slot.
 */
void noop_stub_before_start_camera_motion_ec(void) {}

