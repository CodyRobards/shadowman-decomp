extern void set_actor_state(s32);

/* Current actor (gActor); only the float at +0x80 is read here. The same
 * +0x80 float is compared between actors in resolve_melee_hits (the larger
 * value takes the hit); its exact meaning is not yet pinned down. */
typedef struct {
    u8 pad00[0x80];
    f32 field80;
} ActorRangeCheckState;
extern ActorRangeCheckState *gActor;

/**
 * If range*range is below the current actor's float at +0x80, re-enter the
 * given actor state (via set_actor_state(state & 0xFF), which resets the
 * state's entry fields) and return 1; otherwise return 0. The sole caller,
 * try_enter_actor_state16_when_in_range, passes the tuning-table range for
 * the actor's tuning index and the actor's current state.
 */
s32 reenter_actor_state_if_range_sq_below_actor_field80(f32 range, s32 stateToReenter) {
    f32 rangeSq = range * range;
    if (rangeSq < gActor->field80) {
        set_actor_state(stateToReenter & 0xFF);
        return 1;
    }
    return 0;
}
