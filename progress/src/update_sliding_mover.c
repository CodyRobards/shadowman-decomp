extern char gFrameTicks[];

/* Behaviour state of a sliding mover: state selects the motion
 * (0 = hold at the bottom, 1 = slide up, 2 = hold at the top,
 * 3 = slide down), timer counts down frame ticks between steps. */
typedef struct { u32 state; s32 timer; } SlidingMoverState;

/* Shared configuration of a sliding mover: reload is the number of
 * frame ticks between position steps, max is one past the top
 * position the mover slides to. */
typedef struct { s32 unk00; s32 reload; s32 max; } SlidingMoverConfig;

/* The mover being slid: position is its current offset along the
 * slide (0 at the bottom), config its shared settings. */
typedef struct { s32 position; s32 pad; s32 pad2; s32 pad3; SlidingMoverConfig *config; } SlidingMover;

/* Owner handed to this behaviour through the entry at +8: the mover
 * it slides at +0x68 and the behaviour state at +0x6C. */
typedef struct { char pad[0x68]; SlidingMover *mover; SlidingMoverState *state; } SlidingMoverOwner;

extern s32 gFrameCounters;
#define DT (*(s32 *)((char *)&gFrameTicks))

/**
 * Steps a sliding mover's position, dispatched through a behaviour
 * table. In the moving states (1 up, 3 down) the position advances
 * by one frame-tick unit each time the timer expires and is reloaded;
 * reaching the top (max - 1) or the bottom (0) clamps the position
 * and switches to the matching hold state (2 or 0). States 0 and 2
 * hold the mover at the bottom and top respectively; something else
 * sets the state to 1 or 3 to start a slide.
 */
void update_sliding_mover(void *arg0) {
    SlidingMoverOwner *owner = *(SlidingMoverOwner **)((char *)arg0 + 8);
    SlidingMoverState *state = owner->state;
    SlidingMover *mover = owner->mover;
    SlidingMoverConfig *config = mover->config;
    s32 topPosition;
    switch (state->state) {
    case 2: /* hold at the top */
        break;
    case 0: /* hold at the bottom */
        mover->position = 0;
        break;
    case 1: /* slide up toward max - 1 */
        state->timer -= DT;
        if (state->timer <= 0) {
            mover->position += DT;
            state->timer = config->reload;
        }
        topPosition = config->max - 1;
        if (mover->position >= topPosition) {
            mover->position = topPosition;
            state->state = 2;
        }
        break;
    case 3: /* slide down toward 0 */
        state->timer -= DT;
        if (state->timer <= 0) {
            mover->position -= DT;
            state->timer = config->reload;
        }
        if (mover->position <= 0) {
            mover->position = 0;
            state->state = 0;
        }
        break;
    }
}
