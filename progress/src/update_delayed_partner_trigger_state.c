s32 tick_countdown_timer(void *);
void complete_state_transition(void *);

/* Partner actor node: behaviour-state pointer at +0x6C, behaviour id at +0x7A
 * (set to 1 here to trigger the partner's behaviour). */
typedef struct DelayedPartnerState DelayedPartnerState;
struct DelayedPartnerState {
    u8 pad00[0x14];
    s32 triggerValue;
};
typedef struct DelayedPartner DelayedPartner;
struct DelayedPartner {
    u8 pad00[0x6C];
    DelayedPartnerState *behaviourState;
    u8 pad70[0xA];
    s16 behaviourId;
};

/* Delayed-transition object: state at +8, linked partner at +0xC, and the
 * trigger value at +0x18 copied into the partner's behaviour state. The
 * countdown fields tick_countdown_timer reads live at +0x30/+0x34. */
typedef struct DelayedPartnerTriggerObj DelayedPartnerTriggerObj;
struct DelayedPartnerTriggerObj {
    u8 pad00[8];
    u32 state;
    DelayedPartner *partner;
    u8 pad10[8];
    s32 triggerValue;
};

/**
 * One step of a table-driven delayed state transition (called through a
 * table, no direct callers): states 0 and 2 do nothing; state 1 ticks the
 * countdown and, when it expires, sets the linked partner actor's behaviour
 * id (+0x7A) to 1 and copies this object's trigger value (+0x18) into the
 * partner's behaviour-state field at +0x14, then advances to state 3;
 * state 3 completes the transition. Always returns 1.
 */
s32 update_delayed_partner_trigger_state(DelayedPartnerTriggerObj *obj) {
    u32 state = obj->state;
    DelayedPartner *partner;
    DelayedPartnerState *partnerState;
    switch (state) {
    case 0:
        break;
    case 1:
        if (tick_countdown_timer(obj) != 0) {
            partner = obj->partner;
            partnerState = partner->behaviourState;
            partner->behaviourId = state;
            partnerState->triggerValue = obj->triggerValue;
            obj->state = 3;
        }
        break;
    case 2:
        break;
    case 3:
        complete_state_transition(obj);
        break;
    }
    return 1;
}
