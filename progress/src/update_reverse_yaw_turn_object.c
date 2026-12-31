s32 play_sound(s32, void *, s32);
s32 stop_sound_voice(s32);
s32 flag_is_set(s32);
void set_flag(s32);
extern f32 gFrameDelta;

/**
 * Reverse yaw-turn behaviour for a puzzle object: the state at actor+0x6C (actor is at holder+8)
 * starts at 1, or finishes immediately (yaw jumped back by a fixed step, state 4) if flag 0x65 is
 * already set; state 1 waits for the actor's +0x7A gate word to become 1; state 2 saves the actor yaw
 * (+0x1C), starts a looping sound at its position and sets flag 0x65; state 3 decreases yaw each frame
 * by gFrameDelta * rate until the accumulated turn reaches the limit, then snaps yaw to
 * saved-minus-limit, stops the sound and finishes.
 */
void update_reverse_yaw_turn_object(void *holder) {
    f32 turnStep;
    f32 turnAccumulated;
    f32 maxTurn;
    s32 doneState;
    u8 *state;
    u8 *actor;

    actor = *(u8 **)((u8 *)holder + 8);
    state = *(u8 **)(actor + 0x6C);
    switch (*(u32 *)(state + 8)) {
    case 0:
        *(s32 *)(state + 8) = 1;
        doneState = 4;
        if (flag_is_set(0x65) != 0) {
            *(f32 *)(actor + 0x1C) = *(f32 *)(state + 4) - *(f32 *)0x2033BC;
            *(s32 *)(state + 8) = doneState;
        }
        return;
    case 1:
        if (*(s16 *)(actor + 0x7A) == 1) {
            *(s32 *)(state + 8) = 2;
        }
        break;
    case 2:
        *(s32 *)(state + 0) = 0;
        *(f32 *)(state + 4) = *(f32 *)(actor + 0x1C);
        *(s32 *)(state + 0xC) = play_sound(-1, actor + 0x24, 1);
        set_flag(0x65);
        *(s32 *)(state + 8) = 3;
        return;
    case 3:
        turnStep = gFrameDelta * *(f32 *)0x2033C0;
        *(f32 *)(actor + 0x1C) = *(f32 *)(actor + 0x1C) - turnStep;
        turnAccumulated = *(f32 *)(state + 0) + turnStep;
        maxTurn = *(f32 *)0x2033C4;
        *(f32 *)(state + 0) = turnAccumulated;
        if (maxTurn <= turnAccumulated) {
            *(f32 *)(actor + 0x1C) = *(f32 *)(state + 4) - maxTurn;
            stop_sound_voice(*(s32 *)(state + 0xC));
            *(s32 *)(state + 8) = 4;
        }
        break;
    case 4:
        break;
    }
}
