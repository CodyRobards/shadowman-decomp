void set_actor_state(s32);

/* Actor node fields this helper reads/writes:
 *   fieldC           +0x0C word: nonzero skips the range check below
 *   stateTimer       +0x54 byte: cleared when the in-range state is taken
 *   targetDistanceSq +0x80 float: squared distance to the target, the same
 *                    field is_actor_beyond_weapon_range compares to a
 *                    weapon range squared */
typedef struct {
    u8 pad00[0xC];
    s32 fieldC;
    u8 pad10[0x54 - 0x10];
    s8 stateTimer;
    u8 pad55[0x80 - 0x55];
    f32 targetDistanceSq;
} ActorStateTryNode;

extern ActorStateTryNode *gActor;

/**
 * Tries to move the current actor into `nextState` when its target is in
 * range. If the word at actor+0xC is nonzero the range check is skipped
 * and the actor goes straight to the default state 4. Otherwise the
 * target distance squared at +0x80 must be below `attackRange` squared:
 * then the state timer at +0x54 is cleared and `nextState` is set, or 0 is
 * returned with no state change if out of range. Returns 1 when a state
 * was set. The actor state machine (update_actor_state_machine) calls this from state 1
 * with a weapon range and next state 2.
 */
s32 try_set_actor_state_when_target_in_range(f32 attackRange, s32 nextState) {
    s32 stateToSet = 4;
    if (gActor->fieldC == 0) {
        if (gActor->targetDistanceSq < attackRange * attackRange) {
            gActor->stateTimer = 0;
            stateToSet = nextState & 0xFF;
        } else {
            return 0;
        }
    }
    set_actor_state(stateToSet);
    return 1;
}
