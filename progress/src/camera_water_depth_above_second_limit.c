extern float gWaterSurfaceHeightFromCamera;
int camera_water_depth_above_second_limit(void) { float b = gWaterSurfaceHeightFromCamera; return *(float*)0x20DEB8 < b; }

