extern float gWaterLevel;
extern int gCameraInWater;
extern struct { float waterLevel; int inWater; } gPendingCameraWater;
void apply_camera_water_level(void) {
    /* If this frame's camera-water probe found the camera in water
       (flag 1), publish its water level to the globals the camera
       and effects code reads; the probe result is cleared later in
       the same frame. */
    if (gPendingCameraWater.inWater == 1) {
        gCameraInWater = gPendingCameraWater.inWater;
        gWaterLevel = gPendingCameraWater.waterLevel;
    }
}
