extern float gWaterSurfaceHeightFromCamera;
/**
 * Returns whether the water surface height above the camera exceeds the second depth limit constant
 * (pool float at 0x20DEB8). Called by the camera water-motion updates.
 */
int camera_water_depth_above_second_limit(void) { float waterHeightAboveCamera = gWaterSurfaceHeightFromCamera; return *(float*)0x20DEB8 < waterHeightAboveCamera; }

