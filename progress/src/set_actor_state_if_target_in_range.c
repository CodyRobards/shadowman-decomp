extern char *gActor;
void set_actor_state(u8 state);

/**
 * If the current actor's squared distance to its target (the float at
 * gActor+0x80) is positive and less than range*range, enters the given
 * actor state and returns 1; otherwise returns 0 without changing state.
 * Callers pass a per-actor-type range from a data table (or a constant)
 * and the state to enter when the target is in range.
 */
s32 set_actor_state_if_target_in_range(f32 range, u8 state) {
    f32 targetDistSq = *(f32 *)(gActor + 0x80);
    s32 enteredState = 0;
    if (targetDistSq < range * range && 0.0f < targetDistSq) {
        set_actor_state(state);
        enteredState = 1;
    }
    return enteredState;
}
