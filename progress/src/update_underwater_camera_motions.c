s32 start_motion();
s32 camera_under_water();
extern f32 gWaterSurfaceHeightFromCamera;
extern char gCameraMotion[];
extern char gCamera[];
extern s32 gUnderwater;

void update_underwater_camera_motions(void) {
    if ((gUnderwater != 0) && (gWaterSurfaceHeightFromCamera > *(f32 *)0x218714)) {
        start_motion(gCamera, gCameraMotion, 0x28, 0xA, 0x1E, 2);
    }
    if (camera_under_water() == 0) {
        start_motion(gCamera, gCameraMotion, 0x30, 0xA, 0x46, 2);
    }
}

