typedef struct A { char pad[0x24]; f32 position[3]; char pad2[0x3C]; int *flagPtr; char pad3[0x18]; struct B *entry; } A;
typedef struct B { char pad[0x14]; short actorId; } B;
typedef struct S { char pad[8]; int state; A *actor; } S;
int tick_countdown_timer(S *);
void complete_state_transition(S *);
void play_sound(int, void *, int);

/**
 * Timed actor-behaviour state step (dispatched through a behaviour table; it
 * always returns 1 = handled). State 1 ticks the countdown in the state
 * record: on expiry it sets the actor's flag word to 1 and moves to state 3,
 * playing sounds 0x1BA (looping) and 0x1BB at the actor's position when the
 * actor id (+0x14 of its entry) is 0x14A..0x14C or 0x14E. States 0 and 2 idle;
 * state 3 completes the transition via complete_state_transition.
 */
int update_timed_sound_state(S *timedState) {
    A *actor;
    unsigned state = timedState->state;
    switch (state) {
    case 1:
        if (tick_countdown_timer(timedState)) {
            actor = timedState->actor;
            *actor->flagPtr = 1;
            timedState->state = 3;
            if (actor->entry->actorId >= 0x14A && (actor->entry->actorId < 0x14D || actor->entry->actorId == 0x14E)) {
                play_sound(0x1BA, &actor->position, 1);
                play_sound(0x1BB, &actor->position, 0);
            }
        }
        break;
    case 0:
    case 2:
        break;
    case 3:
        complete_state_transition(timedState);
        break;
    }
    return 1;
}
