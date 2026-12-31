extern char D_8007BE84[];
extern char D_8007BD9C[];
extern f32 gLightDirX;
extern f32 gLightDirY;
extern f32 gLightDirZ;
extern u8 gDirectionalLightColor[];
extern u8 gCamera[];
extern f32 D_8007BDE0;
extern u8 gBaseDirectionalLightColor[];
extern u8 D_8007BE80[];
extern u8 gCameraLevelKind[];
extern f32 gDirectionalShadowFade;
extern f32 gFrameDelta;

s32 trace_line_of_sight(void *, f32 *, f32, s32);
/**
 * Fades the directional light in and out of shadow: traces a long ray from the camera toward the light
 * direction, moves the 0..1 shadow fade toward 0 while the ray is blocked and back toward 1 when clear
 * (at a frame-scaled rate), then writes the base light colour scaled by that fade back into the
 * directional light colour. Called from the camera update, which restores the base colour afterwards.
 */
void update_directional_light_shadow_fade(void) {
    u8 __repair_narrow_0;
    u8 __repair_narrow_1;
    u8 __repair_narrow_2;
    f32 __repair_fzero = 0.0f;

    f32 lightTargetPos[3];
    f32 fadeStep;
    f32 scaledBlue;
    f32 lightRayLength;
    f32 scaledRed;
    f32 fadeLimit;
    u8 *cameraPos;

    cameraPos = gCamera;
    lightRayLength = 2000.0f;
    gBaseDirectionalLightColor[0] = gDirectionalLightColor[0];
    gBaseDirectionalLightColor[1] = gDirectionalLightColor[1];
    gBaseDirectionalLightColor[2] = gDirectionalLightColor[2];
    lightTargetPos[0] = (gLightDirX * lightRayLength) + *(f32 *)(cameraPos + 0x24);
    fadeStep = gFrameDelta * 0.09f;
    lightTargetPos[1] = (gLightDirY * lightRayLength) + *(f32 *)(cameraPos + 0x28);
    lightTargetPos[2] = (gLightDirZ * lightRayLength) + *(f32 *)(cameraPos + 0x2C);
    if (trace_line_of_sight(cameraPos + 0x24, lightTargetPos, 8.0f, 1) != 0) {
        fadeLimit = __repair_fzero;
        if (gDirectionalShadowFade > 0.0f) {
            gDirectionalShadowFade -= fadeStep;
        }
        if (gDirectionalShadowFade < 0.0f)
        {
        gDirectionalShadowFade = fadeLimit;
    }
    } else {
        if (gDirectionalShadowFade < 1.0f) {
            gDirectionalShadowFade += fadeStep;
        }
        fadeLimit = 1.0f;
        if (fadeLimit < gDirectionalShadowFade)
        {
        gDirectionalShadowFade = fadeLimit;
    }
    }

    scaledRed = (f32)gBaseDirectionalLightColor[0] * gDirectionalShadowFade;
    *(f32 *)(((u8 *)&D_8007BE84)) = scaledRed;
    D_8007BDE0 = (f32)gBaseDirectionalLightColor[1] * gDirectionalShadowFade;
    scaledBlue = (f32)gBaseDirectionalLightColor[2] * gDirectionalShadowFade;
    *(f32 *)(((u8 *)&D_8007BD9C)) = scaledBlue;
    __repair_narrow_1 = (u8) (s32)D_8007BDE0;
    __repair_narrow_0 = (u8) (s32)scaledRed;
    gDirectionalLightColor[0] = __repair_narrow_0;
    gDirectionalLightColor[1] = __repair_narrow_1;
    __repair_narrow_2 = (u8) (s32)scaledBlue;
    gDirectionalLightColor[2] = __repair_narrow_2;
}
