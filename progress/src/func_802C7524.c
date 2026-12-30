extern int gInputHeld;
extern int gContacts;
extern short D_80044EB0_16[];
extern char gCameraMotion[], gCamera[];
void start_motion(void *, void *, int, int, int, int);
void func_802C71E4(void);
void update_camera_velocity_motion(void);
void update_camera_underwater_motion(void);

void func_802C7524(void) {
    if (gContacts != 0 && *(short *)((char *)&gContacts + 0x16) != 0) {
        update_camera_velocity_motion();
        if ((gInputHeld & 0x28) == 0x28) {
            start_motion(gCamera, gCameraMotion, 0x95, 10, 20, 2);
        } else if (gInputHeld & 0x01000000) {
            start_motion(gCamera, gCameraMotion, 0x95, 10, 20, 2);
        } else {
            start_motion(gCamera, gCameraMotion, 0xBB, 10, 20, 2);
        }
    }
    func_802C71E4();
    update_camera_underwater_motion();
}

