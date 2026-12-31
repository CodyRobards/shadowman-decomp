typedef struct { u8 pad[0x40]; f32 range; u8 pad2[0x28]; } ActorAttackTuning;
typedef struct { u8 pad[0x3B]; u8 state; u8 subState; u8 pad3D[3]; u8 tuningIndex; u8 pad41[0xC]; s8 retryCooldown; u8 pad4E[6]; u8 field54; } Actor;
extern Actor *gActor;
extern ActorAttackTuning D_00212078[];
u8 reenter_actor_state_if_range_sq_below_actor_field80(f32, u8);
u32 random_next(void);
void set_actor_state(s32);

/**
 * Attack fallback used by the actor state machine (state 4): when the actor
 * is not in substate 3 and is within the tuning row's range, counts down its
 * retry timer; when the timer expires it resets the timer to a random value
 * plus 31, sets the field at +0x54 to 10, enters actor state 0x10, and
 * returns 1. Otherwise returns 0.
 */
s32 try_enter_actor_state16_when_in_range(s32 unusedRange, u32 cooldownRandomRange) {
    if (gActor->subState != 3) {
        if (reenter_actor_state_if_range_sq_below_actor_field80(D_00212078[gActor->tuningIndex].range, gActor->state) == 1) {
            if (gActor->retryCooldown-- <= 0) {
                gActor->retryCooldown = random_next() % cooldownRandomRange;
                gActor->retryCooldown += 0x1F;
                gActor->field54 = 10;
                set_actor_state(0x10);
                return 1;
            }
        } else return 0;
    }
    return 0;
}
