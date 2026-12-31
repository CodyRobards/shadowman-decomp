typedef struct { f32 x, y, z; } LiftVec3;
typedef struct { u32 state; LiftVec3 pos; f32 target; } LiftCamState;
typedef struct { u8 pad00[0x24]; LiftVec3 pos; u8 pad30[0x6C - 0x30]; LiftCamState *state; u8 pad70[0x7A - 0x70]; s16 mode; } LiftCamObj;
typedef struct { u8 pad00[8]; LiftCamObj *obj; } LiftCamArg;
typedef struct { s16 unused0, moveSfx, unused4, arriveSfx; } LiftSfxPair;
typedef struct { u8 pad00[0x24]; LiftVec3 pos; } LiftCamObject;
extern LiftCamObject gCamera;
extern LiftSfxPair gLiftSfxPairs[];
extern s32 gLiftDropSteps9, gLiftDropStepsOther, gLiftCameraMoveHandle, gLevelId;
extern f32 gFrameDelta;
s32 play_sound(s16 soundId, LiftVec3 *pos, s32 looping);
void stop_sound_voice(s32 handle);

/**
 * Updates a lift platform that carries the camera with it: the lift rises
 * toward a target height computed from its base position plus a per-level
 * step count (level 9 uses its own count and sound pair), and gCamera
 * follows the same Y movement. Mode 100 starts the descent (state 4),
 * mode 200 snaps the lift straight to the raised height. Travel starts
 * and arrival stop the looping move sound (gLiftCameraMoveHandle).
 * The *(f32 *)0x2033xx constants are this overlay's float pool values
 * (per-state speeds / step size); they have no symbol in the ROM.
 */
void update_lift_and_camera(LiftCamArg *liftArg) {
    LiftCamObj *lift = liftArg->obj;
    LiftCamState *state = lift->state;
    s32 *stepCount;
    s32 pairIndex;
    f32 step;

    if (gLevelId == 9) {
        pairIndex = 0;
        stepCount = &gLiftDropSteps9;
    } else {
        pairIndex = 1;
        stepCount = &gLiftDropStepsOther;
    }

    switch (lift->mode) {
    case 0:
        if (state->state == 0) {
            state->pos = lift->pos;
            state->target = lift->pos.y;
            state->state = 1;
        }
        break;
    case 1:
        switch (state->state) {
        case 1:
            state->target = state->pos.y + (f32)*stepCount * *(f32 *)0x203334;
            if (lift->pos.y != state->target) {
                state->state = 2;
                gLiftCameraMoveHandle = play_sound(gLiftSfxPairs[pairIndex].moveSfx, &lift->pos, 1);
            }
            break;
        case 2:
            step = gFrameDelta * *(f32 *)0x203338;
            lift->pos.y += step;
            gCamera.pos.y += step;
            if (lift->pos.y > state->target) {
                lift->pos.y = state->target;
                state->state = 1;
                stop_sound_voice(gLiftCameraMoveHandle);
                play_sound(gLiftSfxPairs[pairIndex].arriveSfx, &lift->pos, 0);
            }
            break;
        case 4:
            lift->pos.y -= gFrameDelta * *(f32 *)0x20333C;
            if (lift->pos.y < state->target) {
                lift->pos.y = state->target;
                state->state = 3;
                stop_sound_voice(gLiftCameraMoveHandle);
                play_sound(gLiftSfxPairs[pairIndex].arriveSfx, &lift->pos, 0);
            }
            break;
        }
        break;
    case 100:
        state->state = 4;
        state->target = state->pos.y;
        lift->mode = 1;
        gLiftCameraMoveHandle = play_sound(gLiftSfxPairs[pairIndex].moveSfx, &lift->pos, 1);
        break;
    case 200:
        state->target = state->pos.y + (f32)*stepCount * *(f32 *)0x203340;
        lift->pos.y = state->target;
        state->state = 3;
        lift->mode = 1;
        break;
    }
}
