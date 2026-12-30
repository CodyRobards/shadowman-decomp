extern float gWaterSurfaceHeightFromCamera;
int camera_under_water(void) { float b = gWaterSurfaceHeightFromCamera; return *(float*)0x20DEBC < b; }

