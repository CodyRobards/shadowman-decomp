typedef struct {
    u8 pad[0x2F0];
    f32 startPoint[3];
    f32 prevTarget[3];
    f32 targetPoint[3];
    f32 otherTarget[3];
    f32 velocity[3];
    u8 pad2[0x33C - 0x32C];
    f32 doubledDuration;
    u8 pad3[0x388 - 0x340];
    u8 flag388;
} G;
extern G gScriptQueueState;
extern f32 D_8007C898[3];
extern f32 D_8007C860;

/**
 * Camera/script command handler consuming five floats (args[0] is
 * not read here; args[1..3] are the new target point and args[4] a
 * duration-like value). If the +0x388 flag is set, the start triples
 * are first refreshed from the current targets (prevTarget at +0x2FC
 * takes otherTarget at +0x314, then startPoint at +0x2F0 takes
 * targetPoint at +0x308). The new point is stored into targetPoint
 * (+0x308) and copied to D_8007C898, args[4] to D_8007C860, and
 * doubledDuration (+0x33C) is args[4] + args[4]. The velocity triple
 * at +0x320 is (targetPoint - startPoint) / doubledDuration.
 * Returns args + 5, the next script entry.
 */
f32 *script_set_target_point_308(f32 *args) {
    G *state = &gScriptQueueState;
    f32 x, y, z, w;
    if (state->flag388) {
        state->prevTarget[0] = state->otherTarget[0];
        state->prevTarget[1] = state->otherTarget[1];
        state->prevTarget[2] = state->otherTarget[2];
        state->startPoint[0] = state->targetPoint[0];
        state->startPoint[1] = state->targetPoint[1];
        state->startPoint[2] = state->targetPoint[2];
    }
    x = args[1]; state->targetPoint[0] = x;
    y = args[2]; state->targetPoint[1] = y;
    z = args[3]; state->targetPoint[2] = z;
    w = args[4] + args[4];
    state->doubledDuration = w;
    D_8007C898[0] = args[1];
    D_8007C898[1] = args[2];
    D_8007C898[2] = args[3];
    D_8007C860 = args[4];
    state->velocity[0] = (x - state->startPoint[0]) / w;
    state->velocity[1] = (y - state->startPoint[1]) / w;
    state->velocity[2] = (z - state->startPoint[2]) / w;
    return args + 5;
}
