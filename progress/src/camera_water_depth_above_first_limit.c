extern float gWaterSurfaceHeightFromCamera;
int camera_water_depth_above_first_limit(void) { float b = gWaterSurfaceHeightFromCamera; return b > *(float*)0x20DEB0; }
