typedef struct { f32 x, y, z; } CameraContactVec;
typedef struct { u8 pad0[0x10]; f32 field10; u8 pad14[0x10]; CameraContactVec pos; } CameraContactObject;
typedef struct { u8 pad0[0x40C]; s32 field40C; s32 field410; } CameraMotionData;
typedef struct { u8 pad0[0x2E]; s16 field2E; CameraMotionData *data; } CameraMotionState;
void start_motion(void *, void *, s32, s32, s32, s32);
extern s16 gContactsActiveFlag;
extern f32 D_80045418;
extern u16 gExternalMotionActive;
extern s32 gGroundContactState;
extern f32 gFrameDelta;
extern CameraMotionState gCameraMotion;
extern CameraContactObject gCamera;
extern CameraContactVec gPrevCameraPos;
extern CameraContactVec gGroundContactPos;

/**
 * Check whether the camera has settled on the ground and switch its
 * motion (slot 2) accordingly; called from maybe_check_camera_ground_contact when a camera
 * counter reaches 0x15. With the gContactsActiveFlag mode flag clear, a low
 * camera field10 starts motion 0x12 (after clearing two fields of the
 * camera-motion data), and a finished external motion starts motion 0
 * and records ground contact at the camera position. With the flag
 * set, the same motion-0/ground-contact outcome happens when the
 * motion state is finished or a camera value is past a threshold and
 * the camera barely moved since the previous frame (displacement
 * squared below gFrameDelta times a pool constant). The 0x2183BC/C0/C4
 * addresses are float constants in an unsplit segment.
 */
void check_camera_ground_contact(void) {
    f32 dx, dy, dz;

    if (gContactsActiveFlag == 0) {
        if (gCamera.field10 <= *(f32 *)0x2183BC) {
            gCameraMotion.data->field410 = 0;
            gCameraMotion.data->field40C = 0;
            start_motion(&gCamera, &gCameraMotion, 0x12, 0xA, 0x28, 2);
        }
        if (gExternalMotionActive != 0 && gCameraMotion.field2E >= 0x29) {
            start_motion(&gCamera, &gCameraMotion, 0, 0xA, 0x28, 2);
            gGroundContactState = 2;
            gGroundContactPos = gCamera.pos;
        }
    } else if (gCameraMotion.field2E >= 0x29 || D_80045418 > *(f32 *)0x2183C0) {
        dx = gPrevCameraPos.x - gCamera.pos.x;
        dy = gPrevCameraPos.y - gCamera.pos.y;
        dz = gPrevCameraPos.z - gCamera.pos.z;
        if (dx * dx + dy * dy + dz * dz < gFrameDelta * *(f32 *)0x2183C4) {
            start_motion(&gCamera, &gCameraMotion, 0, 0xA, 0x28, 2);
            gGroundContactState = 2;
            gGroundContactPos = gCamera.pos;
        }
    }
}
