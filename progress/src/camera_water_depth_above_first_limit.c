extern float gWaterSurfaceHeightFromCamera;
/**
 * Returns whether the water surface height above the camera exceeds the first depth limit constant
 * (pool float at 0x20DEB0). Used by the camera water-motion updates.
 */
int camera_water_depth_above_first_limit(void) { float waterHeightAboveCamera = gWaterSurfaceHeightFromCamera; return waterHeightAboveCamera > *(float*)0x20DEB0; }
