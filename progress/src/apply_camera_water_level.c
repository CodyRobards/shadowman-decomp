extern float gWaterLevel;
extern int gCameraInWater;
extern struct { float f; int i; } gPendingCameraWater;
void apply_camera_water_level(void) {
    if (gPendingCameraWater.i == 1) {
        gCameraInWater = gPendingCameraWater.i;
        gWaterLevel = gPendingCameraWater.f;
    }
}

