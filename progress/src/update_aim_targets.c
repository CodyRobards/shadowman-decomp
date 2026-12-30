extern s32 D_80045894;
extern s32 D_80045890;
extern s32 gAltViewActive;
extern s16 gCameraMotion;
extern s16 D_8007551A;
extern s32 gAimSlot;
extern s32 gAimBestScore;
extern s32 D_8002DBD4;
extern s32 D_8002DBE4;
extern s32 gInputHeld;
extern f32 gAimConeHalfAngle;
extern f32 gAimMaxDistSq;
extern void *D_8007BE98[];
extern void *gAimTargets[];
extern void *D_8007BE9C;
extern void *D_8007BDEC;
extern char D_2C1E7C[];
f32 func_802C24F0();
void evaluateTargetCandidate();
void for_each_flagged_object();
void for_each_object();

void update_aim_targets(void) {
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0_4;
    s32 temp_v0;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v1;
    void *temp_v1_2;

    temp_v0 = D_80045894 + 1;
    D_80045894 = temp_v0;
    if (temp_v0 >= 5) {
        D_80045894 = 0;
    }
    D_80045890 = D_80045894;
    D_8007BE98[0] = gAimTargets[0];
    D_8007BE98[1] = gAimTargets[1];
    if ((gAimTargets[0] != NULL) && (*(s16 *)((u8 *)((void **)gAimTargets[0])[0x88 / 4] + 0x16) == 0x10)) {
        D_8007BE98[0] = NULL;
    }
    if (D_8007BE98[1] != NULL) {
        if (*(s16 *)((u8 *)((void **)D_8007BE98[1])[0x88 / 4] + 0x16) == 0x10) {
            D_8007BE98[1] = NULL;
        }
    }
    gAimTargets[0] = NULL;
    gAimTargets[1] = NULL;
    if (gAltViewActive == 0) {
        if ((gCameraMotion != -1) && (gAimSlot = 0, gAimBestScore = 0, temp_fv0 = func_802C24F0(D_8002DBD4), temp_fv0_2 = temp_fv0 * temp_fv0, gAimMaxDistSq = temp_fv0_2, (temp_fv0_2 > 0.0f))) {
            gAimConeHalfAngle = *(f32 *)0x218378;
            if (D_8007BE98[0] != NULL) {
                temp_a0 = ((void **)D_8007BE98[0])[0x88 / 4];
                evaluateTargetCandidate(temp_a0, ((s32 *)temp_a0)[2]);
            }
            if (!(gInputHeld & 0x01800020) || (gAimTargets[0] == NULL)) {
                for_each_flagged_object(D_2C1E7C);
                for_each_object(D_2C1E7C);
            }
        }
        if ((D_8007551A != -1) && (gAimSlot = 1, gAimBestScore = 0, temp_fv0_3 = func_802C24F0(D_8002DBE4), temp_fv0_4 = temp_fv0_3 * temp_fv0_3, gAimConeHalfAngle = *(f32 *)0x21837C, gAimMaxDistSq = temp_fv0_4, (temp_fv0_4 > 0.0f))) {
            if (D_8007BE9C != NULL) {
                temp_a0_2 = ((void **)D_8007BE9C)[0x88 / 4];
                evaluateTargetCandidate(temp_a0_2, ((s32 *)temp_a0_2)[2]);
            }
            if (!(gInputHeld & 0x01800020) || (gAimTargets[1] == NULL) || (gAimTargets[0] == gAimTargets[1])) {
                for_each_flagged_object(D_2C1E7C);
                for_each_object(D_2C1E7C);
            }
        }
    }
    if ((D_8007BE98[0] != NULL) && (((s32 *)((void **)D_8007BE98[0])[0x88 / 4])[0x18 / 4] == 1)) {
        temp_v0_2 = ((void **)D_8007BE98[0])[0x6C / 4];
        ((s32 *)temp_v0_2)[0x48 / 4] &= ~1;
    }
    if ((D_8007BE9C != NULL) && (((s32 *)((void **)D_8007BE9C)[0x88 / 4])[0x18 / 4] == 1)) {
        temp_v0_3 = ((void **)D_8007BE9C)[0x6C / 4];
        ((s32 *)temp_v0_3)[0x48 / 4] &= ~1;
    }
    if ((gAimTargets[0] != NULL) && (((s32 *)((void **)gAimTargets[0])[0x88 / 4])[0x18 / 4] == 1)) {
        temp_v1 = ((void **)gAimTargets[0])[0x6C / 4];
        ((s32 *)temp_v1)[0x48 / 4] |= 1;
    }
    if ((D_8007BDEC != NULL) && (((s32 *)((void **)D_8007BDEC)[0x88 / 4])[0x18 / 4] == 1)) {
        temp_v1_2 = ((void **)D_8007BDEC)[0x6C / 4];
        ((s32 *)temp_v1_2)[0x48 / 4] |= 1;
    }
}

