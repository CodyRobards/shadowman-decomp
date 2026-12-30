typedef struct { u8 pad0[0x1C]; f32 unk1C; u8 pad20[0x28]; f32 unk48; u8 pad4C[0x2C]; f32 unk78; u8 pad7C[0x2C]; f32 unkA8; u8 padAC[0x5C]; f32 unk108; } CameraPoseOffsets;
typedef struct { s32 unk0; s16 state; u8 pad6[0x3E]; CameraPoseOffsets *parts; } CameraMotionState;
typedef struct { u8 pad0[0x1C]; f32 unk1C; } CameraBody;
extern f32 gStickXNeg[];
extern s32 gInputHeld;
extern CameraMotionState gCameraMotion;
extern CameraBody gCamera;
void start_motion(void *, void *, s32, s32, s32, s32);
void update_camera_contact_motion(void);
void update_camera_action_motion(void);
void update_camera_ground_contact(void);
void update_camera_underwater_motion(void);

/**
 * Per-frame camera input update. In lean motion states 6/7 it rolls the
 * camera (gCamera.unk1C) by the X stick, returning to motion 0 when the
 * matching held button is released; the 0x24/0x800000 and 0x28 button
 * combinations start motions 0xA6/0xA7. While the left/right buttons (bits
 * 4/8) are held, five pose offsets lerp toward their held-side targets.
 * Finally it runs the contact, action, ground-contact and underwater
 * camera-motion updates.
 */
void update_camera_lean_motion(void) {
    switch (gCameraMotion.state) {
    case 6:
        gCamera.unk1C -= gFrameDelta * (gStickXNeg[0] * *(const f32 *)0x21850C);
        if (!(gInputHeld & 4)) {
            start_motion(&gCamera, &gCameraMotion, 0, 0xA, 0x4B, 2);
        }
        break;
    case 7:
        gCamera.unk1C += gFrameDelta * (gStickXNeg[1] * *(const f32 *)0x218510);
        if (!(gInputHeld & 8)) {
            start_motion(&gCamera, &gCameraMotion, 0, 0xA, 0x4B, 2);
        }
        break;
    }

    if ((gInputHeld & 0x24) == 0x24 || (gInputHeld & 0x800000)) {
        start_motion(&gCamera, &gCameraMotion, 0xA6, 0xA, 0x3C, 2);
    } else if ((gInputHeld & 0x28) == 0x28) {
        start_motion(&gCamera, &gCameraMotion, 0xA7, 0xA, 0x3C, 2);
    }

    if (gInputHeld & 4) {
        gCameraMotion.parts->unk1C += (*(const f32 *)0x218514 - gCameraMotion.parts->unk1C) * *(const f32 *)0x218518;
        gCameraMotion.parts->unkA8 += (*(const f32 *)0x21851C - gCameraMotion.parts->unkA8) * *(const f32 *)0x218518;
        gCameraMotion.parts->unk78 += (*(const f32 *)0x21851C - gCameraMotion.parts->unk78) * *(const f32 *)0x218518;
        gCameraMotion.parts->unk48 += (*(const f32 *)0x21851C - gCameraMotion.parts->unk48) * *(const f32 *)0x218518;
        gCameraMotion.parts->unk108 += (*(const f32 *)0x218520 - gCameraMotion.parts->unk108) * *(const f32 *)0x218518;
    } else if (gInputHeld & 8) {
        gCameraMotion.parts->unk1C += (*(const f32 *)0x218524 - gCameraMotion.parts->unk1C) * *(const f32 *)0x218528;
        gCameraMotion.parts->unkA8 += (*(const f32 *)0x21852C - gCameraMotion.parts->unkA8) * *(const f32 *)0x218528;
        gCameraMotion.parts->unk78 += (*(const f32 *)0x21852C - gCameraMotion.parts->unk78) * *(const f32 *)0x218528;
        gCameraMotion.parts->unk48 += (*(const f32 *)0x21852C - gCameraMotion.parts->unk48) * *(const f32 *)0x218528;
        gCameraMotion.parts->unk108 += (*(const f32 *)0x218530 - gCameraMotion.parts->unk108) * *(const f32 *)0x218528;
    }

    update_camera_contact_motion();
    update_camera_action_motion();
    update_camera_ground_contact();
    update_camera_underwater_motion();
}
