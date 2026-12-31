typedef struct {
    u8 pad00[0x38];
    u8 subtype; /* +0x38: 0 = no subtype */
    u8 pad39[11];
    unsigned flags; /* +0x44 */
} TimedActorData;
typedef struct {
    u8 pad00[0x6C];
    TimedActorData *objectData; /* +0x6C */
} TimedActorLinkedObject;
typedef struct {
    s32 pad00[2];
    s32 state; /* +0x08 */
    TimedActorLinkedObject *linkedObject; /* +0x0C */
} TimedActorState;
s32 tick_countdown_timer(TimedActorState *);
void complete_state_transition(TimedActorState *);
void start_level_entry(s32);

/**
 * Steps a timed actor's state machine by one tick; always returns 1 and is
 * called through a pointer/table as the actor's per-frame update. Variant of
 * step_timed_actor_state: in state 1, when the countdown timer expires, if
 * the linked object's data flags have bits 0x10010000 set and its subtype
 * byte is 0, it starts level entry 8 before advancing to state 3. State 3
 * completes the transition; states 0 and 2 do nothing.
 */
s32 step_timed_actor_state_to_level_entry(TimedActorState *actor) {
    switch ((unsigned)actor->state) {
    case 1:
        if (tick_countdown_timer(actor) != 0) {
            if (actor->linkedObject->objectData->flags & 0x10010000) {
                if (actor->linkedObject->objectData->subtype == 0) {
                    start_level_entry(8);
                }
            }
            actor->state = 3;
        }
        break;
    case 0:
        break;
    case 2:
        break;
    case 3:
        complete_state_transition(actor);
        break;
    }
    return 1;
}
