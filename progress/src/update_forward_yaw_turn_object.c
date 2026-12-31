s32 play_sound(s32, void *, s32);
s32 stop_sound_voice(s32);
s32 flag_is_set(s32);
extern f32 gFrameDelta;

/**
 * Forward yaw-turn behaviour for a puzzle object: the state at actor+0x6C (actor is at holder+8)
 * starts at 1, or finishes immediately (yaw jumped forward by a fixed step, state 4) if flag 0x65 is
 * already set; state 1 waits for the actor's +0x7A gate word to become 1, then saves the actor yaw
 * (+0x1C), starts a looping sound at its position and goes to state 3; state 3 increases yaw each
 * frame by gFrameDelta * rate until the accumulated turn reaches the limit, then snaps yaw to
 * saved-plus-limit, stops the sound and finishes.
 */
void update_forward_yaw_turn_object(void *holder) {
    f32 turnAccumulated;
    f32 turnStep;
    f32 maxTurn;
    s32 stateId;
    s32 doneState;
    u8 *state;
    u8 *actor;

    actor = *(u8 **)((u8 *)holder + 8);
    state = *(u8 **)(actor + 0x6C);
    stateId = *(s32 *)(state + 8);
    switch (stateId) {
    case 0:
        *(s32 *)(state + 8) = 1;
        doneState = 4;
        if (flag_is_set(0x65) != 0) {
            *(f32 *)(actor + 0x1C) = *(f32 *)(state + 4) + *(f32 *)0x2033C8;
            *(s32 *)(state + 8) = doneState;
        }
        return;
    case 1:
        if (*(s16 *)(actor + 0x7A) == stateId) {
            *(f32 *)(state + 0) = 0.0f;
            *(f32 *)(state + 4) = *(f32 *)(actor + 0x1C);
            *(s32 *)(state + 0xC) = play_sound(-1, actor + 0x24, 1);
            *(s32 *)(state + 8) = 3;
        }
        break;
    case 3:
        turnStep = gFrameDelta * *(f32 *)0x2033CC;
        *(f32 *)(actor + 0x1C) = *(f32 *)(actor + 0x1C) + turnStep;
        turnAccumulated = *(f32 *)(state + 0) + turnStep;
        maxTurn = *(f32 *)0x2033D0;
        *(f32 *)(state + 0) = turnAccumulated;
        if (maxTurn <= turnAccumulated) {
            *(f32 *)(actor + 0x1C) = *(f32 *)(state + 4) + maxTurn;
            stop_sound_voice(*(s32 *)(state + 0xC));
            *(s32 *)(state + 8) = 4;
        }
        break;
    }
}
