void set_flag(s32);
s32 flag_is_set(s32);
extern s32 gFrameTicks;
/**
 * Reverse spring-slide object state machine: waits for its trigger flag (0x62), then springs the
 * actor's +0x2C coordinate from its start value toward the target offset in frame-tick substeps,
 * clamping at the limit and settling done.
 */
void update_reverse_spring_slide_object(void *holder) {
    f32 velocity;
    f32 springForce;
    f32 springOffset;
    s32 stateId;
    s32 ticksLeft;
    u8 *state;
    u8 *actor;
    f32 pos;
    actor = *(u8 **)((u8 *)holder + 8);
    state = *(u8 **)(actor + 0x6C);
    stateId = *(s32 *)(state + 0);
    switch (stateId) {
    case 0:
        if (flag_is_set(0x62) != 0) {
            *(f32 *)(actor + 0x2C) = *(f32 *)(actor + 0x2C) - *(f32 *)0x2037F0;
            *(s32 *)(state + 0) = 3;
            return;
        }
        pos = *(f32 *)(actor + 0x2C);
        *(s16 *)(actor + 0x7A) = 0;
        *(s32 *)(state + 0) = 1;
        *(f32 *)(state + 0xC) = pos;
        return;
    case 1:
        if (*(s16 *)(actor + 0x7A) == stateId) {
            set_flag(0x62);
            *(s32 *)(state + 0) = 2;
            {
                f32 zero = 0.0f;
                *(f32 *)(state + 8) = zero;
                *(f32 *)(state + 4) = zero;
            }
        }
        return;
    case 2:
        ticksLeft = *(s32 *)((u8 *)&gFrameTicks);
        if (ticksLeft != 0) {
            f32 targetOffset = *(f32 *)0x2037F4;
            f32 springFactor = *(f32 *)0x2037F8;
            f32 maxVelocityStep = *(f32 *)0x2037FC;
            do {
                springForce = (targetOffset - *(f32 *)(state + 8)) * springFactor;
                velocity = *(f32 *)(state + 4);
                if (velocity < springForce) {
                    *(f32 *)(state + 4) = velocity + maxVelocityStep;
                } else {
                    *(f32 *)(state + 4) = springForce;
                }
                ticksLeft -= 1;
                *(f32 *)(state + 8) = *(f32 *)(state + 8) + *(f32 *)(state + 4);
            } while (ticksLeft != 0);
        }
        springOffset = *(f32 *)(state + 8);
        if (springOffset > *(f32 *)0x203800) {
            *(f32 *)(state + 8) = *(f32 *)0x203800;
            *(s32 *)(state + 0) = 4;
        }
        *(f32 *)(actor + 0x2C) = *(f32 *)(state + 0xC) - *(f32 *)(state + 8);
        break;
    }
}
