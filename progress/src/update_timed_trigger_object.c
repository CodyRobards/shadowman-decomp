typedef struct { f32 x, y, z; } TriggerVec3;
typedef struct { s32 state; s32 timer; } TimedTriggerState;
typedef struct { u8 pad00[0x24]; TriggerVec3 position; u8 pad30[0x38]; s32 *stateOut; TimedTriggerState *state; u8 pad70[0x0A]; s16 trigger; } TimedTriggerObject;
typedef struct { u8 pad00[8]; TimedTriggerObject *object; } TimedTriggerHolder;
extern s32 gFrameTicks;
extern s32 D_8002D4B4;
s32 find_level_spawn_arg(TriggerVec3 *);
void set_object_spawn_arg(TimedTriggerObject *, s32);
void play_sound(s32, TriggerVec3 *, s32);

/**
 * Updates a trigger-driven object (holder -> object, trigger word at
 * object +0x7A), called through the object table. State 0 initialises the
 * state from the level spawn arg at the object's position (falling back
 * to the trigger word) and clears the trigger. Trigger 1 toggles between
 * states 1 and 2; trigger 3 in state 1 (when the mode word D_8002D4B4 is
 * 1 or 2) enters the timed state 3 with a 0x28-tick timer that counts
 * down by gFrameTicks and returns to state 1. Transitions write the
 * linked output word (2 in state 1, 0 otherwise), play sound 0x1BC (or
 * the no-op -1) at the object position, and sync the level spawn arg.
 */
void update_timed_trigger_object(TimedTriggerHolder *holder) {
    TimedTriggerObject *object = holder->object;
    TimedTriggerState *state = object->state;
    s32 *stateOut = object->stateOut;
    s32 spawnArg;

    switch (state->state) {
    case 0:
        spawnArg = find_level_spawn_arg(&object->position);
        if (spawnArg != -1) {
            state->state = spawnArg;
            if (spawnArg == 1) {
                *stateOut = 2;
            } else {
                *stateOut = 0;
            }
        } else {
            if (object->trigger == 0) {
                state->state = 1;
                *stateOut = 2;
            } else {
                state->state = 2;
                *stateOut = 0;
            }
            set_object_spawn_arg(object, state->state);
        }
        object->trigger = 0;
        break;
    case 1:
        if (object->trigger == 1) {
            state->state = 2;
            object->trigger = 0;
            *stateOut = 0;
            play_sound(0x1BC, &object->position, 0);
            set_object_spawn_arg(object, state->state);
        } else if (object->trigger == 3) {
            if ((u32)(D_8002D4B4 - 1) < 2) {
                state->state = 3;
                state->timer = 0x28;
                *stateOut = 0;
                object->trigger = 0;
                play_sound(0x1BC, &object->position, 0);
                set_object_spawn_arg(object, state->state);
            }
        }
        break;
    case 2:
        if (object->trigger == 1) {
            state->state = 1;
            object->trigger = 0;
            *stateOut = 2;
            play_sound(-1, &object->position, 0);
            set_object_spawn_arg(object, state->state);
        }
        break;
    case 3:
        state->timer -= gFrameTicks;
        if (state->timer < 0) {
            state->state = 1;
            object->trigger = 0;
            *stateOut = 2;
            play_sound(-1, &object->position, 0);
            set_object_spawn_arg(object, state->state);
        }
        break;
    }
}
