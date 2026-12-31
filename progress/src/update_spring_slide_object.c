void set_flag(s32);
s32 flag_is_set(s32);
s32 play_sound(s16, s32, s32);
typedef struct { f32 v[4]; } Quad57DCC;
extern Quad57DCC gSlideStartValues;
extern s32 gFrameTicks;
/**
 * Spring-slide object state machine: picks a start value, waits for its trigger flag, winds the slide
 * velocity down, then springs the actor along its axis until it reaches the limit and settles done.
 */
void update_spring_slide_object(void *obj) {
    f32 springForce;
    f32 velocity;
    s32 ticksLeft;
    u8 *state;
    u8 *actor;
    Quad57DCC startValues = gSlideStartValues;
    actor = *(u8 **)((u8 *)obj + 8);
    state = *(u8 **)(actor + 0x6C);
    switch (*(s32 *)state) {
    case 0:
        *(s32 *)(state + 4) = *(s16 *)(actor + 0x7A);
        *(s16 *)(actor + 0x7A) = 0;
        if (flag_is_set(0x5E) != 0) {
            *(f32 *)(actor + 0x28) = *(f32 *)(actor + 0x28) + *(f32 *)0x2037D8;
            *(s32 *)(state + 0) = 4;
            return;
        }
        *(f32 *)(state + 8) = startValues.v[*(s32 *)(state + 4)];
        {
            f32 startPos = *(f32 *)(actor + 0x28);
            *(s32 *)(state + 0) = 1;
            *(f32 *)(state + 0x10) = startPos;
        }
        return;
    case 1:
        if (*(s16 *)(actor + 0x7A) == 1) {
            set_flag(0x5E);
            *(f32 *)(state + 0xC) = 0.0f;
            *(s32 *)(state + 0) = 2;
        }
        return;
    case 2:
        *(f32 *)(state + 8) = *(f32 *)(state + 8) - *(f32 *)0x2037DC;
        if (*(f32 *)(state + 8) < 0.0f) {
            *(s32 *)(state + 0) = 3;
            *(f32 *)(state + 8) = 0.0f;
            play_sound(0x1C6, (s32)(actor + 0x24), 0);
            play_sound(*(u16 *)(state + 6) + 0x1C5, (s32)(actor + 0x24), 0);
        }
        return;
    case 3:
        ticksLeft = *(s32 *)((u8 *)&gFrameTicks);
        if (ticksLeft != 0) {
            f32 targetOffset = *(f32 *)0x2037E0;
            f32 springFactor = *(f32 *)0x2037E4;
            f32 maxVelocityStep = *(f32 *)0x2037E8;
            do {
                springForce = (targetOffset - *(f32 *)(state + 0xC)) * springFactor;
                velocity = *(f32 *)(state + 8);
                if (velocity < springForce) {
                    *(f32 *)(state + 8) = velocity + maxVelocityStep;
                } else {
                    *(f32 *)(state + 8) = springForce;
                }
                ticksLeft -= 1;
                *(f32 *)(state + 0xC) = *(f32 *)(state + 0xC) + *(f32 *)(state + 8);
            } while (ticksLeft != 0);
        }
        if (*(f32 *)(state + 0xC) > *(f32 *)0x2037EC) {
            *(f32 *)(state + 0xC) = *(f32 *)0x2037EC;
            *(s32 *)(state + 0) = 4;
            play_sound(0x1C7, (s32)(actor + 0x24), 0);
        }
        *(f32 *)(actor + 0x28) = *(f32 *)(state + 0x10) + *(f32 *)(state + 0xC);
        break;
    }
}
