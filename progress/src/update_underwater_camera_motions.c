s32 start_motion();
s32 camera_under_water();
extern f32 gWaterSurfaceHeightFromCamera;
extern char gCameraMotion[];
extern char gCamera[];
extern s32 gUnderwater;

/**
 * Keeps the camera's slot-2 motion in step with being underwater. While gUnderwater is set and the
 * water surface is above the camera by more than the threshold float at 0x218714, it (re)starts motion
 * 0x28 on gCamera/gCameraMotion (start frame 0xA, length/value 0x1E); once camera_under_water()
 * reports the camera is out of the water, it starts motion 0x30 instead (start frame 0xA, 0x46).
 * Called from the camera update paths.
 */
void update_underwater_camera_motions(void) {
    if ((gUnderwater != 0) && (gWaterSurfaceHeightFromCamera > *(f32 *)0x218714)) {
        start_motion(gCamera, gCameraMotion, 0x28, 0xA, 0x1E, 2);
    }
    if (camera_under_water() == 0) {
        start_motion(gCamera, gCameraMotion, 0x30, 0xA, 0x46, 2);
    }
}

