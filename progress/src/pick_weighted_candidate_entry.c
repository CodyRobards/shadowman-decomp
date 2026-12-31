void append_candidate_entry(void *, s32 *, u16 *);
s32 *pick_random_candidate_entry(void *, s32 *, u16);
s32 is_actor_beyond_weapon_range();
s32 random_next();
extern s32 D_80033208;
extern s32 D_80033270;
extern s32 D_800332F0;
extern s32 D_80033420;
extern s32 D_800334E8;
extern s32 D_800335DC;
extern s32 D_80033658;
extern s32 D_800336A8;
extern s32 D_800336BC;
extern s32 D_80033700;
extern s32 D_80033738;
extern void *gBody;
extern f32 gCameraPosY;
extern void *gType3Object;

/**
 * Builds a weighted list of candidate entries for this actor and picks one at random from it. The
 * three weight bytes at actor+0x120 decide which group a random roll falls in; the group offered
 * depends on whether the actor is beyond its weapon's range and on the camera height. Falls back to a
 * fixed default entry when no candidate qualifies.
 */
s32 *pick_weighted_candidate_entry(void *actor) {
    s32 candidates[0x50 / sizeof(s32)];
    u16 candidateCount;
    s32 *result;
    f32 cameraY;
    f32 cameraYChecked;
    f32 heightLimit;
    s32 beyondRange;
    s32 roll;
    u32 totalWeight;
    u32 runningTotal1;
    u32 runningTotal2;
    u8 firstWeight;
    void *weights;

    candidateCount = 0;
    if ((*(u8 *)((s8 *)actor + 1)) == 0) {
        cameraY = gCameraPosY;
        heightLimit = 480.00003f;
        if (heightLimit <= cameraY) {
            return &D_800335DC;
        }
        if (heightLimit <= (*(f32 *)((s8 *)gBody + 0x28))) {
            return &D_800335DC;
        }
        return &D_800336BC;
    }
    beyondRange = is_actor_beyond_weapon_range();
    weights = (*(void **)((s8 *)actor + 0x120));
    totalWeight = *(u8 *)((s8 *)weights + 0);
    runningTotal1 = totalWeight + (*(u8 *)((s8 *)weights + 1)); totalWeight = runningTotal1;
    runningTotal2 = totalWeight + (*(u8 *)((s8 *)weights + 2)); totalWeight = runningTotal2;
    roll = random_next() % (s32)totalWeight;
    cameraYChecked = gCameraPosY;
    if (480.00003f <= cameraYChecked) {
        switch (beyondRange & 0xFF) {
        case 0:
            append_candidate_entry(candidates, &D_80033658, &candidateCount);
            append_candidate_entry(candidates, &D_800336A8, &candidateCount);
            break;
        case 1:
            append_candidate_entry(candidates, &D_80033208, &candidateCount);
            append_candidate_entry(candidates, &D_80033270, &candidateCount);
            append_candidate_entry(candidates, &D_80033270, &candidateCount);
            append_candidate_entry(candidates, &D_800332F0, &candidateCount);
        }
    } else {
        firstWeight = (*(u8 *)((s8 *)weights + 0));
        if ((u32)roll < firstWeight) {
            switch (beyondRange & 0xFF) {
            case 0:
                append_candidate_entry(candidates, &D_80033658, &candidateCount);
                append_candidate_entry(candidates, &D_800336A8, &candidateCount);
                append_candidate_entry(candidates, &D_800336A8, &candidateCount);
                append_candidate_entry(candidates, &D_800336A8, &candidateCount);
                break;
            case 1:
                if ((*(u8 *)((s8 *)gType3Object + 0x142)) == 0) {
                    append_candidate_entry(candidates, &D_80033208, &candidateCount);
                    append_candidate_entry(candidates, &D_80033270, &candidateCount);
                    append_candidate_entry(candidates, &D_80033270, &candidateCount);
                    append_candidate_entry(candidates, &D_80033270, &candidateCount);
                    append_candidate_entry(candidates, &D_800332F0, &candidateCount);
                } else {
                    append_candidate_entry(candidates, &D_800334E8, &candidateCount);
                }
            }
        } else {
            u32 weightThroughSecond;
            weightThroughSecond = firstWeight + (*(u8 *)((s8 *)weights + 1));
            if ((u32)roll < weightThroughSecond) {
                switch (beyondRange & 0xFF) {
                case 0:
                    append_candidate_entry(candidates, &D_800336A8, &candidateCount);
                    break;
                case 1:
                    append_candidate_entry(candidates, &D_80033420, &candidateCount);
                }
            } else if ((u32)roll < (u32)(weightThroughSecond + (*(u8 *)((s8 *)weights + 2)))) {
                append_candidate_entry(candidates, &D_80033700, &candidateCount);
            }
        }
    }
    result = pick_random_candidate_entry(actor, candidates, candidateCount);
    if (result == NULL) {
        result = &D_80033738;
    }
    return result;
}
