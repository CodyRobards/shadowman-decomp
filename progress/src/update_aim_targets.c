extern s32 D_80045894;
extern s32 gAimEvalThrottleCounter;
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
f32 get_aim_range();
void evaluate_target_candidate();
void for_each_flagged_object();
void for_each_object();

/**
 * Each frame, cycle the aim slot and re-evaluate auto-aim for both players/views: clears invalid
 * previous targets, scores candidates in range, sweeps flagged and all objects when needed, then sets
 * or clears the target-highlight flag (bit 0) on the previous and newly chosen targets.
 */
void update_aim_targets(void) {
    f32 aimRange;
    f32 aimRangeSq;
    f32 aimRangeSecond;
    f32 aimRangeSecondSq;
    s32 cyclePos;
    void *prevTargetEntry;
    void *prevTargetEntrySecond;
    void *prevTargetOwner;
    void *prevTargetOwnerSecond;
    void *aimTargetOwner;
    void *aimTargetOwnerSecond;

    cyclePos = D_80045894 + 1;
    D_80045894 = cyclePos;
    if (cyclePos >= 5) {
        D_80045894 = 0;
    }
    gAimEvalThrottleCounter = D_80045894;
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
        if ((gCameraMotion != -1) && (gAimSlot = 0, gAimBestScore = 0, aimRange = get_aim_range(D_8002DBD4), aimRangeSq = aimRange * aimRange, gAimMaxDistSq = aimRangeSq, (aimRangeSq > 0.0f))) {
            gAimConeHalfAngle = *(f32 *)0x218378;
            if (D_8007BE98[0] != NULL) {
                prevTargetEntry = ((void **)D_8007BE98[0])[0x88 / 4];
                evaluate_target_candidate(prevTargetEntry, ((s32 *)prevTargetEntry)[2]);
            }
            if (!(gInputHeld & 0x01800020) || (gAimTargets[0] == NULL)) {
                for_each_flagged_object(D_2C1E7C);
                for_each_object(D_2C1E7C);
            }
        }
        if ((D_8007551A != -1) && (gAimSlot = 1, gAimBestScore = 0, aimRangeSecond = get_aim_range(D_8002DBE4), aimRangeSecondSq = aimRangeSecond * aimRangeSecond, gAimConeHalfAngle = *(f32 *)0x21837C, gAimMaxDistSq = aimRangeSecondSq, (aimRangeSecondSq > 0.0f))) {
            if (D_8007BE9C != NULL) {
                prevTargetEntrySecond = ((void **)D_8007BE9C)[0x88 / 4];
                evaluate_target_candidate(prevTargetEntrySecond, ((s32 *)prevTargetEntrySecond)[2]);
            }
            if (!(gInputHeld & 0x01800020) || (gAimTargets[1] == NULL) || (gAimTargets[0] == gAimTargets[1])) {
                for_each_flagged_object(D_2C1E7C);
                for_each_object(D_2C1E7C);
            }
        }
    }
    if ((D_8007BE98[0] != NULL) && (((s32 *)((void **)D_8007BE98[0])[0x88 / 4])[0x18 / 4] == 1)) {
        prevTargetOwner = ((void **)D_8007BE98[0])[0x6C / 4];
        ((s32 *)prevTargetOwner)[0x48 / 4] &= ~1;
    }
    if ((D_8007BE9C != NULL) && (((s32 *)((void **)D_8007BE9C)[0x88 / 4])[0x18 / 4] == 1)) {
        prevTargetOwnerSecond = ((void **)D_8007BE9C)[0x6C / 4];
        ((s32 *)prevTargetOwnerSecond)[0x48 / 4] &= ~1;
    }
    if ((gAimTargets[0] != NULL) && (((s32 *)((void **)gAimTargets[0])[0x88 / 4])[0x18 / 4] == 1)) {
        aimTargetOwner = ((void **)gAimTargets[0])[0x6C / 4];
        ((s32 *)aimTargetOwner)[0x48 / 4] |= 1;
    }
    if ((D_8007BDEC != NULL) && (((s32 *)((void **)D_8007BDEC)[0x88 / 4])[0x18 / 4] == 1)) {
        aimTargetOwnerSecond = ((void **)D_8007BDEC)[0x6C / 4];
        ((s32 *)aimTargetOwnerSecond)[0x48 / 4] |= 1;
    }
}

