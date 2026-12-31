extern float gWaterSurfaceHeightFromCamera;
int is_camera_underwater(void) { float b = gWaterSurfaceHeightFromCamera; return *(float*)0x20DEB4 < b; }

