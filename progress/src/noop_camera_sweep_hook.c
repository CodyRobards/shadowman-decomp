/**
 * Does nothing and returns immediately. sweep_with_collision_response calls it when the sweep state is
 * the camera sweep (gCameraSweep) and then leaves; it is a stubbed-out response hook in the camera
 * collision code.
 */
void noop_camera_sweep_hook(void) {}

