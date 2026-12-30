extern int start_motion(void *, void *, int, int, int, int);
extern int camera_object_scan_is_clear();
extern int gInputHeld;
extern char gCameraMotion[];
extern char gCamera[];

void update_camera_idle_motion(void) {
    if (!(gInputHeld & 2)) {
        if (camera_object_scan_is_clear() != 0) {
            start_motion(gCamera, gCameraMotion, 1, 0xA, 0x4B, 2);
        } else {
            start_motion(gCamera, gCameraMotion, 0, 0xA, 0x4B, 2);
        }
    }
}

