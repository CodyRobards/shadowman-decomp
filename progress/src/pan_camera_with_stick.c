#define FLD(p, o) (*(f32 *)((u8 *)(p) + (o)))

typedef struct {
    u8 pad00[4];
    s16 mode;
    u8 pad06[0x3E];
    u8 *obj;
} S_D_80075518;

extern s32 gInputHeld;
extern f32 gStickXNeg;
extern f32 gStickXPos;
extern f32 gFrameDelta;
extern S_D_80075518 gCameraMotion;
extern s32 gCamera;
void camera_update_noop_hook(void);

/**
 * Pans the camera sideways from the held stick/buttons: right (held bit 4) subtracts
 * 2*frameDelta*panSpeedScale*gStickXNeg from the camera yaw field at gCamera+0x1C, left (bit 8) adds
 * the gStickXPos-scaled amount; in camera-motion mode 4 the motion object's five float fields
 * (+0x1C,+0x48,+0x78,+0xA8,+0x108) are lerped toward fixed per-direction constants from the ROM pool
 * (0x2183E8.. / 0x2183F8..). With no stick the five fields decay toward zero by the pool factor at
 * 0x218408. Bit 0x20 cancels panning entirely.
 */
void pan_camera_with_stick(f32 panSpeedScale) {
    f32 t, k;
    s32 heldButtons;
    u8 *cameraBytes;

    camera_update_noop_hook();
    heldButtons = gInputHeld;
    if (heldButtons & 0x20) {
        return;
    }
    if (heldButtons & 4) {
        cameraBytes = (u8 *)&gCamera;
        FLD(cameraBytes, 0x1C) -= ((2.0f * gFrameDelta) * panSpeedScale) * gStickXNeg;
        if (gCameraMotion.mode == 4) {
            t = *(f32 *)0x2183EC;
            FLD(gCameraMotion.obj, 0x1C) += (*(f32 *)0x2183E8 - FLD(gCameraMotion.obj, 0x1C)) * t;
            k = *(f32 *)0x2183F0;
            FLD(gCameraMotion.obj, 0xA8) += (k - FLD(gCameraMotion.obj, 0xA8)) * t;
            FLD(gCameraMotion.obj, 0x78) += (k - FLD(gCameraMotion.obj, 0x78)) * t;
            k -= FLD(gCameraMotion.obj, 0x48);
            k *= t;
            FLD(gCameraMotion.obj, 0x48) += k;
            FLD(gCameraMotion.obj, 0x108) += (*(f32 *)0x2183F4 - FLD(gCameraMotion.obj, 0x108)) * t;
        }
    } else if (heldButtons & 8) {
        cameraBytes = (u8 *)&gCamera;
        FLD(cameraBytes, 0x1C) += ((2.0f * gFrameDelta) * panSpeedScale) * gStickXPos;
        if (gCameraMotion.mode == 4) {
            t = *(f32 *)0x2183FC;
            FLD(gCameraMotion.obj, 0x1C) += (*(f32 *)0x2183F8 - FLD(gCameraMotion.obj, 0x1C)) * t;
            k = *(f32 *)0x218400;
            FLD(gCameraMotion.obj, 0xA8) += (k - FLD(gCameraMotion.obj, 0xA8)) * t;
            FLD(gCameraMotion.obj, 0x78) += (k - FLD(gCameraMotion.obj, 0x78)) * t;
            k -= FLD(gCameraMotion.obj, 0x48);
            k *= t;
            FLD(gCameraMotion.obj, 0x48) += k;
            FLD(gCameraMotion.obj, 0x108) += (*(f32 *)0x218404 - FLD(gCameraMotion.obj, 0x108)) * t;
        }
    } else {
        k = *(f32 *)0x218408;
        FLD(gCameraMotion.obj, 0x1C) += (-FLD(gCameraMotion.obj, 0x1C)) * k;
        FLD(gCameraMotion.obj, 0xA8) += (-FLD(gCameraMotion.obj, 0xA8)) * k;
        FLD(gCameraMotion.obj, 0x78) += (-FLD(gCameraMotion.obj, 0x78)) * k;
        FLD(gCameraMotion.obj, 0x48) += (-FLD(gCameraMotion.obj, 0x48)) * k;
        FLD(gCameraMotion.obj, 0x108) += (-FLD(gCameraMotion.obj, 0x108)) * k;
    }
}

