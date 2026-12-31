s32 random_next();
void set_actor_state();
extern void *gBody;
extern void *gActor;

/* The current actor's attack-timer fields (offsets as in
 * init_actor_attack_from_nodes' ActorAttackState):
 *   attackPhase      +0x92 small phase value (0, or 1/2)
 *   stateCountdown   +0xA2 ticks down to 0, then the actor changes state
 *   rangeFloatB4     +0xB4 compared against gBody+0x28 below
 *   randomTimerBC/C8/CC  +0xBC/+0xC8/+0xCC randomised attack durations
 *   attackFloatC4    +0xC4 duration the countdown is reloaded from */
typedef struct { unsigned char pad_0[0x92]; unsigned short attackPhase; unsigned char pad_94[0xE]; short stateCountdown; unsigned char pad_A4[0x10]; float rangeFloatB4; unsigned char pad_B8[4]; float randomTimerBC; unsigned char pad_C0[4]; float attackFloatC4; float randomTimerC8; float randomTimerCC; } ActorAttackTimers;
#define P ((ActorAttackTimers *)gActor)

/**
 * Update the current actor's attack timers. While the countdown (+0xA2) is
 * running it ticks down, and when it reaches 0 the actor moves to state
 * nextState. When the countdown has expired (<= 0) it is reloaded from
 * attackFloatC4 and the +0xBC/+0xC8/+0xCC durations are randomised between
 * two constants each (random_next & 0x3F >= 0x20 picks the second), with
 * +0xCC getting a third constant when rangeFloatB4 is below the body's
 * +0x28 range or the attack phase is 1/2.
 */
void update_actor_attack_timers(s32 nextState) {
    f32 bodyRange;
    f32 actorRange;

    if (P->stateCountdown <= 0) {
        P->stateCountdown = (s16)P->attackFloatC4;
        P->randomTimerBC = *(f32 *)0x2154FC;
        if ((random_next() & 0x3F) >= 0x20) {
            P->randomTimerBC = *(f32 *)0x215500;
        }
        P->randomTimerCC = *(f32 *)0x215504;
        bodyRange = *(f32 *)((u8 *)gBody + 0x28);
        actorRange = P->rangeFloatB4;
        if (((actorRange < bodyRange) || ((u32)(P->attackPhase - 1) < 2U)) && ((actorRange - *(f32 *)0x215508) < bodyRange)) {
            P->randomTimerCC = *(f32 *)0x21550C;
        }
        if (P->attackPhase != 0) {
            P->randomTimerC8 = *(f32 *)0x215510;
            if ((random_next() & 0x3F) >= 0x20) {
                P->randomTimerC8 = *(f32 *)0x215514;
            }
        }
    } else if (--P->stateCountdown == 0) {
        set_actor_state(nextState & 0xFF);
    }
}
