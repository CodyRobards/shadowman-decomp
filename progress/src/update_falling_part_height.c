extern int flag_is_set(int);
extern void start_level_entry(int);
extern int gFrameTicks;

/**
 * Updates a falling part's height: state 0 latches its start height (or drops a step and finishes if
 * flag 0x83 is set), state 1 waits for flag 0x83 then arms the fall, and state 2 accelerates it
 * downward each frame tick until it has fallen the limit or flag 0xA5 ends it.
 */
void update_falling_part_height(void *entry) {
    char *actor = *(char **)((char *)entry + 8);
    char *state = *(char **)(actor + 0x6C);
    int mode = *(int *)state;
    int tick;
    int frameTicks;
  int tickCount;
    float fallVelocity;
    float fallLimit;
    float gravityStep;
    switch (mode) {
    case 0:
        if (flag_is_set(0x83) != 0) {
            *(float *)(actor + 0x28) = *(float *)(actor + 0x28) - *(float *)0x203928;
            *(int *)state = 3;
        } else {
            *(float *)(state + 4) = *(float *)(actor + 0x28);
            *(int *)state = 1;
        }
        *(short *)(actor + 0x7A) = 0;
        return;
    case 1:
        if (flag_is_set(0x83) != 0) {
            *(float *)(state + 8) = 0.0f;
            *(int *)state = 2;
        }
        if (*(short *)(actor + 0x7A) == mode) {
            start_level_entry(0xA);
            *(short *)(actor + 0x7A) = 0;
        }
        return;
    case 2:
        frameTicks = gFrameTicks;
        if (frameTicks > 0) {
            gravityStep = *(float *)0x20392C;
            tick = 0;
            tickCount = frameTicks;
            do {
                fallVelocity = *(float *)(state + 8) - gravityStep;
                *(float *)(state + 8) = fallVelocity;
                *(float *)(actor + 0x28) = *(float *)(actor + 0x28) + fallVelocity;
                tick++;
            } while (tick < tickCount);
        }
        fallLimit = *(float *)0x203930;
        if (fallLimit < *(float *)(state + 4) - *(float *)(actor + 0x28)) {
            *(int *)state = 3;
        }
        if (flag_is_set(0xA5) != 0) {
            *(float *)(actor + 0x28) = *(float *)(actor + 0x28) - fallLimit;
            *(int *)state = 3;
        }
        return;
    }
}

