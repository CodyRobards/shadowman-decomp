typedef struct {
    u8 pad[0x2FC];
    f32 prevTarget[3];
    u8 pad2[0x314 - 0x308];
    f32 otherTarget[3];
    u8 pad3[0x32C - 0x320];
    f32 velocity[3];
    f32 doubledDuration;
    u8 pad4[0x388 - 0x33C];
    u8 flag388;
} G;
extern G gScriptQueueState;
extern f32 D_8007C878[3];
extern f32 D_8007C85C;

/**
 * Script command handler consuming five floats (args[0] is not read
 * here; args[1..3] are the new target point and args[4] a
 * duration-like value). Twin of script_set_target_point_308, but it
 * stores the point into otherTarget at +0x314: if flag388 (+0x388) is
 * set, prevTarget (+0x2FC) is first refreshed from otherTarget. The
 * point is copied to D_8007C878, args[4] to D_8007C85C, and
 * doubledDuration (+0x338) is args[4] + args[4]. The velocity triple
 * at +0x32C is (otherTarget - prevTarget) / doubledDuration.
 * Returns args + 5, the next script entry.
 */
f32 *script_set_target_point_314(f32 *args) {
    G *state = &gScriptQueueState;
    f32 x, y, z, w;
    if (state->flag388) {
        state->prevTarget[0] = state->otherTarget[0];
        state->prevTarget[1] = state->otherTarget[1];
        state->prevTarget[2] = state->otherTarget[2];
    }
    x = args[1]; state->otherTarget[0] = x;
    y = args[2]; state->otherTarget[1] = y;
    z = args[3]; state->otherTarget[2] = z;
    w = args[4] + args[4]; state->doubledDuration = w;
    D_8007C878[0] = args[1];
    D_8007C878[1] = args[2];
    D_8007C878[2] = args[3];
    D_8007C85C = args[4];
    state->velocity[0] = (x - state->prevTarget[0]) / w;
    state->velocity[1] = (y - state->prevTarget[1]) / w;
    state->velocity[2] = (z - state->prevTarget[2]) / w;
    return args + 5;
}
