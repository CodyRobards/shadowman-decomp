typedef struct { char pad[0x10]; f32 f; } S;
extern S gCamera;
extern char gCameraMotion[];
extern s32 gUnderwater;
s32 start_motion();

/**
 * While underwater, damps the camera field at gCamera+0x10 by a ROM constant
 * factor and restarts camera motion 0x29 on gCameraMotion.
 */
void update_camera_underwater_motion(void) {
    if (gUnderwater != 0) {
        gCamera.f = gCamera.f * *(f32 *)0x2186EC;
        start_motion(&gCamera, gCameraMotion, 0x29, 0xA, 0x32, 2);
    }
}
