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
void func_802C392C(void);

void pan_camera_with_stick(f32 arg0) {
    f32 t, k;
    s32 flags;
    u8 *g;

    func_802C392C();
    flags = gInputHeld;
    if (flags & 0x20) {
        return;
    }
    if (flags & 4) {
        g = (u8 *)&gCamera;
        FLD(g, 0x1C) -= ((2.0f * gFrameDelta) * arg0) * gStickXNeg;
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
    } else if (flags & 8) {
        g = (u8 *)&gCamera;
        FLD(g, 0x1C) += ((2.0f * gFrameDelta) * arg0) * gStickXPos;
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

