typedef struct { s32 w[3]; } Words3;
s32 play_sound_at();
s32 play_sound();
extern f32 gFrameDelta;

/* State at object+0x6C: phase 0/1/2, the position words captured at
 * phase 0, and the current slide offset from the base position. */
typedef struct {
    s32 phase;
    Words3 basePosWords;
    f32 offset;
} PingPongSlideState;

/* Object layout shared with update_oscillating_object: position words
 * at +0x24 (the first word is the sliding coordinate), state pointer
 * at +0x6C, and a direction s16 at +0x7A read once at phase 0. */
typedef struct {
    u8 pad00[0x24];
    Words3 positionWords;
    u8 pad30[0x3C];
    PingPongSlideState *state;
    u8 pad70[0x0A];
    s16 directionFlag;
} PingPongSlideObject;

typedef struct {
    u8 pad00[8];
    PingPongSlideObject *object;
} PingPongSlideArg;

/**
 * Ping-pong slide update for a puzzle object, called through a table.
 * Phase 0: capture the object's position words as the base, pick the
 * direction from directionFlag (zero: slide up from phase 1; nonzero:
 * shift base.x by the constant at 0x20388C and start at phase 2),
 * zero the offset and play sound 0x7F at the position. Phase 1: grow
 * the offset by gFrameDelta * (constant at 0x203890); past the limit
 * (0x203894) clamp, play sound 0x1D2 and switch to phase 2. Phase 2:
 * shrink the offset by gFrameDelta * (0x203898); below zero clamp to
 * zero, play 0x1D2 and switch back to phase 1. Phases 1/2 write
 * position.x = base.x + offset each frame. The position copy is made
 * as integer words, as in the ROM (lw/sw).
 */
void update_pingpong_slide_object(PingPongSlideArg *node) {
    PingPongSlideObject *object;
    PingPongSlideState *state;
    s32 phase;
    f32 newOffset;
    f32 newOffset2;
    f32 limit;

    object = node->object;
    state = object->state;
    phase = state->phase;
    switch (phase) {
    case 0:
        state->basePosWords = object->positionWords;
        if (object->directionFlag == 0) {
            state->phase = 1;
        } else {
            *(f32 *) &state->basePosWords.w[0] = *(f32 *) &state->basePosWords.w[0] - *(f32 *)0x20388C;
            state->phase = 2;
        }
        state->offset = 0.0f;
        object->directionFlag = 0;
        play_sound_at(&object->positionWords, 0x7F, -1);
        return;
    case 1:
        newOffset = state->offset + (gFrameDelta * *(f32 *)0x203890);
        limit = *(f32 *)0x203894;
        state->offset = newOffset;
        if (limit < newOffset) {
            play_sound(0x1D2, &object->positionWords, 0);
            state->offset = limit;
            state->phase = 2;
        }
        *(f32 *) &object->positionWords.w[0] = *(f32 *) &state->basePosWords.w[0] + state->offset;
        return;
    case 2:
        newOffset2 = state->offset - (gFrameDelta * *(f32 *)0x203898);
        state->offset = newOffset2;
        if (newOffset2 < 0.0f) {
            play_sound(0x1D2, &object->positionWords, 0);
            state->offset = 0.0f;
            state->phase = 1;
        }
        *(f32 *) &object->positionWords.w[0] = *(f32 *) &state->basePosWords.w[0] + state->offset;
        return;
    }
}
