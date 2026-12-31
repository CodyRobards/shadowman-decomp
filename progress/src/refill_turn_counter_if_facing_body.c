s32 random_next();
f32 get_actor_yaw_difference();
extern void *gActor;

/**
 * Refills the actor's aim turn counter (+0x9E) when the actor has turned to
 * face the body within a yaw window. Only runs while the u16 flag at +0x96
 * and the s16 flag at +0xA4 are both zero. It shifts the target yaw
 * difference by a constant, wraps it back by one turn if needed, and if the
 * result lies between the two window constants it sets +0xA4 to 1 and loads
 * +0x9E with a random count of 3..6. Called by update_actor_aim_timer when
 * the counter wraps to zero.
 */
void refill_turn_counter_if_facing_body(void) {
    f32 twoPiConstant;
    f32 shiftedYawDifference;

    if ((*(u16 *)((s8 *)gActor + 0x96) == 0) && (*(s16 *)((s8 *)gActor + 0xA4) == 0)) {
        shiftedYawDifference = get_actor_yaw_difference() + *(f32 *)0x2144C4;
        if (shiftedYawDifference < 0.0f) {
            shiftedYawDifference += *(f32 *)0x2144C8;
        }
        twoPiConstant = *(f32 *)0x2144CC;
        if (twoPiConstant < shiftedYawDifference) {
            shiftedYawDifference -= twoPiConstant;
        }
        if ((*(f32 *)0x2144D0 < shiftedYawDifference) && (shiftedYawDifference < *(f32 *)0x2144D4)) {
            *(s16 *)((s8 *)gActor + 0xA4) = 1;
            *(s16 *)((s8 *)gActor + 0x9E) = (s16) ((random_next() & 3) + 3);
        }
    }
}
