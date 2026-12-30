typedef struct { s32 x; f32 y; s32 z; } BurstLiftVec;
typedef struct { u32 state; BurstLiftVec basePos; f32 target; } BurstLiftState;
typedef struct { u8 p0[0x24]; BurstLiftVec pos; u8 p30[0x3C]; BurstLiftState *state; u8 p70[0xA]; s16 mode; } BurstLiftObj;
typedef struct { u8 p0[8]; BurstLiftObj *obj; } BurstLiftArg;
extern BurstLiftObj gCamera;
void init_burst_effect2(void);

/**
 * Update a camera-carrying lift that rises by a fixed height, pauses at
 * the top, and then re-arms. Mode 0 captures the base position into the
 * lift state. In mode 1, state 1 computes the target height (base Y plus
 * a pool constant) and starts the rise (state 2) if the lift is not
 * already there; state 2 raises the lift and the camera together until
 * the target, then waits in state 5 while `target` counts down as a
 * timer, after which it returns to state 1 and starts the second camera
 * burst effect. Mode 200 snaps the lift straight to the raised height.
 * The *(f32 *)0x2033xx constants are this overlay's float pool (rise
 * height, rise speed, pause length, snap height); they have no symbol.
 */
void update_burst_lift(BurstLiftArg *arg) {
    BurstLiftObj *lift = arg->obj;
    BurstLiftState *state = lift->state;
    f32 step;

    switch (lift->mode) {
    case 0:
        if (state->state == 0) {
            state->basePos = lift->pos;
            state->target = lift->pos.y;
            state->state = 1;
        }
        break;
    case 1:
        switch (state->state) {
        case 1:
            state->target = state->basePos.y + *(f32 *)0x203344;
            if (lift->pos.y == state->target) {
            } else {
                state->state = 2;
            }
            break;
        case 2:
            step = gFrameDelta * *(f32 *)0x203348;
            lift->pos.y += step;
            gCamera.pos.y += step;
            if (lift->pos.y > state->target) {
                lift->pos.y = state->target;
                state->state = 5;
                state->target = *(f32 *)0x20334C;
            }
            break;
        case 5:
            state->target -= gFrameDelta;
            if (state->target < 0.0f) {
                state->state = 1;
                init_burst_effect2();
            }
            break;
        }
        break;
    case 0xC8:
        state->target = state->basePos.y + *(f32 *)0x203350;
        lift->pos.y = state->target;
        state->state = 3;
        break;
    }
}
