s32 play_sound(s32, void *, s32);
s32 stop_sound_voice(s32);
s32 set_flag(s32);
s32 flag_is_set(s32);
extern f32 gFrameDelta;

/* The actor a task holder points at (holder+8): its position, and the
 * gate word at +0x7A that other code sets to release the slide. */
typedef struct {
    unsigned char pad0[0x24];
    f32 pos[3];
    unsigned char pad30[0x4A];
    s16 gate;
} SlideActor;

/* The actor's slide state block (actor+0x6C). */
typedef struct {
    s32 stateId;
    f32 startY;
    f32 targetY;
    s32 soundVoice;
} SlideState;

/**
 * Slide-down behaviour for a puzzle object, in the style of
 * update_yaw_turn_object. State 0 records the actor's Y and a target a
 * fixed distance below it, jumping straight to the target (state 3) if
 * flag 0x9E is already set. State 1 waits for the actor's gate word to
 * become 1; with flag 0x65 set it starts a looping sound at the actor,
 * sets flag 0x9E and moves to state 2, otherwise it clears the gate.
 * State 2 lowers the actor's Y by gFrameDelta per frame until the target
 * is reached, then stops the sound and finishes (state 3).
 */
void update_slide_down_object(void *holder) {
    f32 t;
    f32 currentY;
    f32 dropDistance;
    s32 stateId;
    s32 doneState;
    SlideActor *actor;
    SlideState *state;

    actor = *(SlideActor **)((s8 *)holder + 8);
    state = *(SlideState **)((s8 *)actor + 0x6C);
    stateId = state->stateId;
    switch ((u32)stateId) {
    case 0:
        state->startY = actor->pos[1];
        dropDistance = *(f32 *)0x2033D4;
        currentY = actor->pos[1];
        currentY = currentY - dropDistance;
        state->targetY = currentY;
        state->stateId = 1;
        doneState = 3;
        if (flag_is_set(0x9E) != 0) {
            actor->pos[1] = state->targetY;
            state->stateId = doneState;
        }
        return;
    case 1:
        if (actor->gate == stateId) {
            if (flag_is_set(0x65) != 0) {
                state->soundVoice = play_sound(-1, actor->pos, 1);
                set_flag(0x9E);
                state->stateId = 2;
                return;
            }
            actor->gate = 0;
            return;
        }
        break;
    case 2:
        currentY = actor->pos[1];
        if (state->targetY < currentY) {
            t = currentY - gFrameDelta;
            actor->pos[1] = t;
            currentY = state->targetY;
            if (t < currentY) {
                actor->pos[1] = currentY;
                stop_sound_voice(state->soundVoice);
                state->stateId = 3;
                return;
            }
        }
        break;
    }
}
