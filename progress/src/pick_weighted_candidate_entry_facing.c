typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 weight[3]; } Weights;
typedef struct { u8 unk0; u8 flag1; u8 pad2[2]; f32 x; f32 y; f32 z; u8 pad10[0x110]; Weights *weights; } WeightedActor;
typedef struct { s32 unk0; f32 m[9]; } G80075598;
extern G80075598 gCameraTransform;
extern char D_800314B0[];
extern char D_800314F4[];
extern char D_80031544[];
extern char D_80031594[];
extern char D_800315E4[];
extern char D_80031634[];
extern char D_80031678[];
extern char D_800316C8[];
extern char D_80031730[];
extern char D_800317F0[];
extern char D_80031840[];
extern char D_80031878[];
s32 is_actor_beyond_weapon_range(void);
s32 random_next(void);
void append_candidate_entry(void *, char *, u16 *);
char *pick_random_candidate_entry(void *, void *, u16);
void transform_vector(f32, f32, f32, void *, void *);

/**
 * Builds a weighted candidate list for this actor and picks one at random from
 * it (see pick_random_candidate_entry for the qualification tests). The three
 * weight bytes at actor+0x120 decide which entry group a random roll selects;
 * the group offered depends on whether the actor is beyond its weapon's range.
 * In range, an extra entry is added when the camera forward vector points away
 * from the actor's x/z vector (or on a 1-in-8 roll). Falls back to a fixed
 * default entry when flag1 is clear or no candidate qualifies. Called through
 * a pointer/table; sibling variant of pick_weighted_candidate_entry.
 */
char *pick_weighted_candidate_entry_facing(WeightedActor *actor) {
    char *candidates[20];
    Vec3 forward;
    u16 candidateCount;
    u8 beyondRange;
    s32 totalWeight;
    u32 roll;
    Weights *weights;
    char *picked;

    candidateCount = 0;
    if (actor->flag1 == 0) {
        return D_800317F0;
    }
    beyondRange = is_actor_beyond_weapon_range();
    weights = actor->weights;
    totalWeight = weights->weight[0] + weights->weight[1] + weights->weight[2];
    roll = random_next() % totalWeight;
    if (roll < weights->weight[0]) {
        switch (beyondRange) {
        case 0:
            append_candidate_entry(candidates, D_800314B0, &candidateCount);
            append_candidate_entry(candidates, D_800314F4, &candidateCount);
            append_candidate_entry(candidates, D_80031544, &candidateCount);
            append_candidate_entry(candidates, D_80031634, &candidateCount);
            append_candidate_entry(candidates, D_80031594, &candidateCount);
            append_candidate_entry(candidates, D_800315E4, &candidateCount);
            append_candidate_entry(candidates, D_800316C8, &candidateCount);
            break;
        case 1:
            append_candidate_entry(candidates, D_800316C8, &candidateCount);
            transform_vector(0.0f, 0.0f, 1.0f, &forward, gCameraTransform.m);
            if (forward.x * actor->x + forward.z * actor->z < 0.0f || random_next() % 8 == beyondRange) {
                append_candidate_entry(candidates, D_80031730, &candidateCount);
            }
            break;
        }
    } else if (roll < weights->weight[0] + weights->weight[1]) {
        switch (beyondRange) {
        case 0:
            append_candidate_entry(candidates, D_80031678, &candidateCount);
            break;
        case 1:
            append_candidate_entry(candidates, D_80031678, &candidateCount);
            break;
        }
    } else if (roll < weights->weight[0] + weights->weight[1] + weights->weight[2]) {
        append_candidate_entry(candidates, D_80031840, &candidateCount);
    }
    picked = pick_random_candidate_entry(actor, candidates, candidateCount);
    if (picked == NULL) {
        picked = D_80031878;
    }
    return picked;
}
