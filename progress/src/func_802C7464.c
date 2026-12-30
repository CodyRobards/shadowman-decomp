typedef struct { s32 a; char pad[0x12]; s16 b; } S;
void start_motion(void *, void *, s32, s32, s32, s32);
void func_802C71E4(void);
void update_camera_velocity_motion(void);
void update_camera_underwater_motion(void);
extern s32 gInputHeld;
extern S gContacts;
extern s32 gCameraMotion;
extern s32 gCamera;

void func_802C7464(void) {
    if (gContacts.a != 0 && gContacts.b != 0) {
        update_camera_velocity_motion();
        if ((gInputHeld & 0x24) == 0x24) {
            start_motion(&gCamera, &gCameraMotion, 0x91, 0xA, 0x14, 2);
        } else if (gInputHeld & 0x800000) {
            start_motion(&gCamera, &gCameraMotion, 0x91, 0xA, 0x14, 2);
        } else {
            start_motion(&gCamera, &gCameraMotion, 0xBA, 0xA, 0x14, 2);
        }
    }
    func_802C71E4();
    update_camera_underwater_motion();
}

