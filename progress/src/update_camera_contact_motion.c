/* Camera-contact anim state: contactOffset (+0x3A0) receives the clamped
 * camera-space component, field40C/field410 (+0x40C/+0x410) are cleared on
 * entry, and field1600 (+0x1600) receives a constant in the &2 branch. */
typedef struct { u8 pad0[0x3A0]; f32 contactOffset; u8 pad3A4[0x68]; s32 field40C; s32 field410; u8 pad414[0x11EC]; f32 field1600; } CameraAnimState;
typedef struct { u8 pad0[0x30]; CameraAnimState *anim; } CameraMotionActor;
typedef struct { u8 pad0[0xC]; f32 x, y, z; u8 pad18[0x1C]; f32 m[9]; } CameraBody;
typedef struct { s32 field0; u8 pad4[0x12]; s16 field16; u8 pad18[0x368]; f32 contactValue; } ContactState;
extern s32 gInputHeld;
extern s32 gCameraButton80Latch;
extern ContactState gContacts;
extern CameraMotionActor gCameraMotion;
extern CameraBody gCamera;
void transform_vector_by_matrix(f32, f32, f32, void *, void *);
void start_motion(void *, void *, s32, s32, s32, s32);

/**
 * One-shot camera contact reaction, called from the per-frame camera motion dispatcher: when the
 * 0x80 input bit is held, the latch gCameraButton80Latch is still clear, and both contact gates are nonzero,
 * it clears the anim fields at +0x40C/+0x410, transforms the camera position by the camera matrix,
 * sets the latch, and starts a slot-2 motion depending on the held direction bit: bit 1 zeroes the
 * camera position, clamps the camera-space z component to the ROM maximum, and starts motion 0x22;
 * bit 2 clamps it to the ROM minimum, stores a ROM constant at +0x1600, and starts motion 0x65;
 * otherwise it clears contactOffset and starts motion 0xF. Each branch also stores a ROM constant
 * in gContacts.contactValue.
 */
void update_camera_contact_motion(void) {
    f32 cameraSpaceVector[3];

    if ((gInputHeld & 0x80) && gCameraButton80Latch == 0 && gContacts.field16 != 0 && gContacts.field0 != 0) {
        gCameraMotion.anim->field410 = 0;
        gCameraMotion.anim->field40C = 0;
        transform_vector_by_matrix(gCamera.x, gCamera.y, gCamera.z, cameraSpaceVector, gCamera.m);
        gCameraButton80Latch = 1;
        if (gInputHeld & 1) {
            gCamera.x = 0;
            gCamera.y = 0;
            gCamera.z = 0;
            if (cameraSpaceVector[2] > *(f32 *)0x218430) {
                cameraSpaceVector[2] = *(f32 *)0x218430;
            }
            gCameraMotion.anim->contactOffset = cameraSpaceVector[2];
            start_motion(&gCamera, &gCameraMotion, 0x22, 0xA, 0xA, 2);
            gContacts.contactValue = *(f32 *)0x218434;
        } else if (gInputHeld & 2) {
            if (cameraSpaceVector[2] < *(f32 *)0x218438) {
                cameraSpaceVector[2] = *(f32 *)0x218438;
            }
            gCameraMotion.anim->field1600 = *(f32 *)0x21843C;
            start_motion(&gCamera, &gCameraMotion, 0x65, 0xA, 0xA, 2);
            gContacts.contactValue = *(f32 *)0x218440;
        } else {
            gCameraMotion.anim->contactOffset = 0.0f;
            start_motion(&gCamera, &gCameraMotion, 0xF, 0xA, 0x14, 2);
            gContacts.contactValue = *(f32 *)0x218444;
        }
    }
}
