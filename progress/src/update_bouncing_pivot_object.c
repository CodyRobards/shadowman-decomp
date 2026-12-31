s32 flag_is_set(s32);
void build_matrix(f32 *,f32 *,f32 *);
void play_sound(s32, void *, s32);
typedef struct { s32 state; unsigned char pad_4[8]; f32 vel; } BouncePivotState;
typedef struct { u8 pad0[0x18]; f32 angle; u8 pad1C[8]; f32 position[4]; f32 matrix[4]; u8 pad44[0x28]; BouncePivotState *data; u8 pad70[0xA]; s16 triggered; } BouncePivotObject;
typedef struct { u8 pad0[8]; BouncePivotObject *obj; } BouncePivotHolder;
extern s32 gFrameTicks;
/**
 * Bouncing pivot puzzle object (same object layout as update_spring_object:
 * angle at +0x18, position at +0x24, matrix at +0x34, trigger word at +0x7A).
 * State 0 clears the trigger and arms the object (state 1), or, if flag 0x9A
 * is already set, snaps it straight to its resting angle (0x203838) in state 4.
 * State 1 waits for the trigger, then plays sound 0x1CF, enters state 2 and
 * releases the swing with the initial velocity at 0x20383C. States 2 and 3 run
 * the swing integration for gFrameTicks substeps: velocity gains angle times
 * the gain at 0x203840 each substep, and when the angle crosses the threshold
 * at 0x203844 downward the object bounces back above the threshold (offset
 * 0x203848), its velocity reversing times the restitution at 0x20384C, with
 * sound 0x1D0 on the first bounce (state 2 to 3); once the rebound velocity
 * drops below the limit at 0x203850 the object settles at the threshold in
 * state 4. The rotation matrix is rebuilt from the angle every frame.
 */
void update_bouncing_pivot_object(BouncePivotHolder *holder) {
    BouncePivotObject *obj = holder->obj;
    BouncePivotState *data = obj->data;
    s32 substeps;
    s32 releaseState, bounceState;
    f32 prevAngle;
    f32 accelGain, thresholdAngle, bounceLift, bounceDamp, settleSpeedLimit;

    switch (data->state) {
    case 0:
        obj->triggered = 0;
        data->state = 1;
        if (flag_is_set(0x9A) != 0) {
            obj->angle = *(f32 *)0x203838;
            data->state = 4;
            build_matrix(&obj->angle, obj->matrix, obj->position);
        }
        break;
    case 1:
        if (obj->triggered == 1) {
            play_sound(0x1CF, obj->position, 0);
            data->state = 2;
            data->vel = *(f32 *)0x20383C;
        }
        break;
    case 2:
    case 3:
        substeps = gFrameTicks;
        if (substeps != 0) {
            releaseState = 2;
            bounceState = 3;
            accelGain = *(f32 *)0x203840;
            thresholdAngle = *(f32 *)0x203844;
            bounceLift = *(f32 *)0x203848;
            bounceDamp = *(f32 *)0x20384C;
            settleSpeedLimit = *(f32 *)0x203850;
        update:
                data->vel += obj->angle * accelGain;
                prevAngle = obj->angle;
                obj->angle = prevAngle + data->vel;
                if (thresholdAngle < prevAngle && obj->angle <= thresholdAngle) {
                    do { if (data->state == releaseState) {
                        play_sound(0x1D0, obj->position, 0);
                        data->state = bounceState;
                    } } while (0);
                    obj->angle = -obj->angle - bounceLift + thresholdAngle;
                    data->vel = -(data->vel * bounceDamp);
                    if (data->vel < settleSpeedLimit) {
                        data->state = 4;
                        obj->angle = thresholdAngle;
                    }
                }
            if (--substeps != 0) goto update;
        }
        build_matrix(&obj->angle, obj->matrix, obj->position);
        break;
    }
}
