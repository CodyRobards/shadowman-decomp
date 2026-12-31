extern float gWaterSurfaceHeightFromCamera;
/**
 * Returns whether the camera is underwater: the water surface height above the camera exceeds the
 * underwater threshold constant (pool float at 0x20DEB4). Callers use it to pick contact sounds and
 * underwater particles.
 */
int is_camera_underwater(void) { float waterHeightAboveCamera = gWaterSurfaceHeightFromCamera; return *(float*)0x20DEB4 < waterHeightAboveCamera; }

