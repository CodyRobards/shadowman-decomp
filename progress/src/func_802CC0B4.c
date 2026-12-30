typedef struct { char pad[4]; s16 f4; char pad2[0x2A]; char *p30; } G;
s32 start_motion(void *, void *, s32, s32, s32, s32);
void apply_camera_input_to_axes(void);
void check_contact_vertices_for_camera_motion(void);
void update_camera_underwater_motion(void);
extern s32 gInputHeld;
extern f32 gMotionAccumY;
extern s16 D_80044EC6;
extern f32 gCameraInputAxisRateY;
extern G gCameraMotion;
extern char gCamera[];

void func_802CC0B4(void) {
    *(s32 *)(gCameraMotion.p30 + 0x410) = 0;
    *(s32 *)(gCameraMotion.p30 + 0x40C) = 0;
    if (D_80044EC6 != 0) {
        check_contact_vertices_for_camera_motion();
        if (gCameraMotion.f4 != 0x14) {
            if (gInputHeld & 2) {
                start_motion(gCamera, &gCameraMotion, 0x15, 0xA, 0xA, 2);
            } else {
                start_motion(gCamera, &gCameraMotion, 0x16, 0xA, 0x14, 2);
            }
        }
    }
    if (gInputHeld & 0x80) {
        gMotionAccumY = gCameraInputAxisRateY;
    }
    apply_camera_input_to_axes();
    update_camera_underwater_motion();
}

