/* State-machine object whose +0xC links to the effect owner freed on expiry. */
typedef struct { s32 pad0[4]; void *effectEmitter; } EffectOwner;
typedef struct { s32 pad0[2]; u32 state; EffectOwner *effectOwner; } DelayedStateObj;

extern s32 tick_countdown_timer(DelayedStateObj *);
extern void complete_state_transition(DelayedStateObj *);
extern void free_effect_emitter_if_expired(void *);

/**
 * One step of a table-driven delayed state transition (no direct callers):
 * state 0/2 does nothing; state 1 ticks the countdown and, when it expires,
 * frees the linked effect emitter (if any) and advances to state 3; state 3
 * completes the transition. Always returns 1.
 */
s32 update_delayed_emitter_state(DelayedStateObj *obj) {
    EffectOwner *owner;
    switch (obj->state) {
    case 1:
        if (tick_countdown_timer(obj) != 0) {
            owner = obj->effectOwner;
            if (owner->effectEmitter != 0) {
                free_effect_emitter_if_expired(owner->effectEmitter);
                owner->effectEmitter = 0;
            }
            obj->state = 3;
        }
        break;
    case 0:
    case 2:
        break;
    case 3:
        complete_state_transition(obj);
        break;
    }
    return 1;
}
