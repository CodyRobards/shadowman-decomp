extern f32 gFrameDelta;
typedef struct { f32 a; f32 b; s32 st; } S1;
typedef struct { char pad0[0x1C]; f32 f; char pad1[0x4C]; s32 p; s32 pad2; } S0;

/**
 * Timed yaw-turn behaviour for a puzzle object (no direct callers; reached through a pointer/table):
 * the actor is at holder+8 and its turn state at actor+0x6C (accumulated turn at +0, saved yaw at +4,
 * state id at +8). State 0 waits for the gate word at actor+0x7A to become 1, then saves the actor yaw
 * (+0x1C), zeroes the accumulated turn and enters state 1. State 1 increases the yaw each frame by
 * gFrameDelta * ROM rate (0x2033A0) and accumulates the same step; when the accumulated turn reaches
 * the ROM total (0x2033A4) it clears the gate word, snaps yaw to saved yaw + total and returns to
 * state 0.
 */
void update_timed_yaw_turn_object(void *holder) {
    char *actor = *(char **)((char *)holder + 8);
    S1 *state = *(S1 **)(actor + 0x6C);
    s16 gateWord;
    f32 turnStep;
    switch (state->st) {
    case 0:
        gateWord = *(s16 *)(actor + 0x7A);
        if (gateWord == 1) {
            state->a = 0.0f;
            state->b = *(f32 *)(actor + 0x1C);
            state->st = gateWord;
            return;
        }
        return;
    case 1:
        turnStep = gFrameDelta * *(f32 *)0x2033A0;
        *(f32 *)(actor + 0x1C) = *(f32 *)(actor + 0x1C) + turnStep;
        state->a += turnStep;
        if (*(f32 *)0x2033A4 <= state->a) {
            *(s16 *)(actor + 0x7A) = 0;
            *(f32 *)(actor + 0x1C) = state->b + *(f32 *)0x2033A4;
            state->st = 0;
        } else {
            return;
        }
        break;
    }
}

