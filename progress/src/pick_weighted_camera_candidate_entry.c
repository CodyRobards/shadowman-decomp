typedef struct { f32 x, y, z; } Vec8028702C;
typedef struct { u8 a, b, c; } Weights8028702C;
typedef struct { u8 unk0; u8 unk1; u8 pad2[2]; f32 unk4; f32 unk8; f32 unkC; u8 pad10[0x110]; Weights8028702C *weights; } Obj8028702C;
void append_candidate_entry(s32 *, void *, u16 *);
void *pick_random_candidate_entry(void *, s32 *, u16);
s32 is_actor_beyond_weapon_range(void);
u32 random_next(void);
void transform_vector(f32, f32, f32, void *, void *);
extern char D_8003489C[];
extern char D_800348E0[];
extern char D_80034924[];
extern char D_80034974[];
extern char D_80034A58[];
extern char D_80034A90[];
extern char D_80034AC8[];
extern char D_80034B00[];
extern char gCameraMatrix[];

/**
 * For an actor with its flag byte clear it returns the default entry D_80034A90. Otherwise it rolls
 * against the three weight bytes at actor+0x120 to build a candidate list (the offered entries depend
 * on weapon range and, for the first group, on the camera-forward/dot test), picks a random qualifying
 * entry, and falls back to D_80034B00 when none qualifies.
 */
void *pick_weighted_camera_candidate_entry(Obj8028702C *actor) {
    s32 candidates[20];
    Vec8028702C cameraForward;
    u16 candidateCount;
    Weights8028702C *weightSet;
    u8 beyondRange;
    s32 total;
    u32 roll;
    void *chosen;

    candidateCount = 0;
    if (actor->unk1 == 0) {
        return D_80034A90;
    }
    beyondRange = is_actor_beyond_weapon_range();
    weightSet = actor->weights;
    total = weightSet->a + weightSet->b + weightSet->c;
    roll = (s32)random_next() % total;
    if (roll < weightSet->a) {
        switch (beyondRange) {
        case 0:
            append_candidate_entry(candidates, D_8003489C, &candidateCount);
            append_candidate_entry(candidates, D_800348E0, &candidateCount);
            append_candidate_entry(candidates, D_80034924, &candidateCount);
            break;
        case 1:
            transform_vector(0.0f, 0.0f, 1.0f, &cameraForward, gCameraMatrix);
            if (cameraForward.x * actor->unk4 + cameraForward.z * actor->unkC < 0.0f || (s32)random_next() % 8 == 1) {
                append_candidate_entry(candidates, D_80034A90, &candidateCount);
            } else {
                append_candidate_entry(candidates, D_80034B00, &candidateCount);
            }
            append_candidate_entry(candidates, D_80034974, &candidateCount);
            break;
        }
    } else if (roll < weightSet->a + weightSet->b) {
        switch (beyondRange) {
        case 0:
            append_candidate_entry(candidates, D_80034A58, &candidateCount);
            break;
        case 1:
            append_candidate_entry(candidates, D_80034974, &candidateCount);
            break;
        }
    } else if (roll < weightSet->a + weightSet->b + weightSet->c) {
        append_candidate_entry(candidates, D_80034AC8, &candidateCount);
    }
    chosen = pick_random_candidate_entry(actor, candidates, candidateCount);
    if (chosen == NULL) {
        chosen = D_80034B00;
    }
    return chosen;
}

