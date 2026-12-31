extern f32 gFrameDelta;
/**
 * update_sliding_door_x_triggered - one-shot sliding door/platform that
 * moves along its local X axis. Sibling of update_sliding_door_x (same
 * state-block layout), but triggered differently and never slides back.
 *
 * States: 0 = initialise the travel limit from the info record and wait
 * (3), 3 = wait until this object's model state (+0x7A) is 1 (activated),
 * then play sound 0xF0, start a looping slide sound at the door position
 * and slide (4), 5 = finished (the looping voice is stopped on arrival).
 * Outside state 3 the nearby actors are sent to this object's node.
 */
typedef struct { f32 x, y, z; } SlidingVec3;
typedef struct { u8 pad0[0x12]; u16 travelAmount; } SlidingDoorInfo;
typedef struct { s32 state; u8 pad4[0x18]; s32 timer; s32 limit; } SlidingDoorState;
typedef struct {
    u8 pad0[0x24];
    SlidingVec3 pos;
    u8 pad30[4];
    u8 mtx[0x30];
    SlidingDoorInfo *info;
    u8 pad68[4];
    SlidingDoorState *stateBlock;
    u8 pad70[0xA];
    s16 modelState;
} SlidingDoor;
typedef struct { u8 pad0[8]; SlidingDoor *door; } SlidingDoorEntry;
s32 send_nearby_actors_to_node(void *, f32);
s32 play_sound(s16, void *, s32);
void stop_sound_voice(s32);
void transform_vector(f32, f32, f32, void *, void *);
extern void *gView;
extern s32 gSlideSoundVoice;

#define SLIDE_T_STATE_INIT    0
#define SLIDE_T_STATE_WAIT_TRIGGER 3
#define SLIDE_T_STATE_SLIDING 4
#define SLIDE_T_STATE_DONE    5
#define SLIDE_T_ACTIVATED     1
#define SLIDE_T_START_SOUND   0xF0

void update_sliding_door_x_triggered(SlidingDoorEntry *entry) {
    SlidingDoor *door = entry->door;
    SlidingDoorState *state = door->stateBlock;
    SlidingVec3 moveVec;
    s32 slideStep;

    if (state->state != SLIDE_T_STATE_WAIT_TRIGGER) {
        send_nearby_actors_to_node(door, 40000.0f);
    }
    switch ((u32)state->state) {
    case SLIDE_T_STATE_INIT:
        state->limit = door->info->travelAmount * *(f32 *)0x203378;
        state->timer = 0;
        state->state = SLIDE_T_STATE_WAIT_TRIGGER;
        gSlideSoundVoice = -1;
        return;
    case SLIDE_T_STATE_WAIT_TRIGGER:
        if (door->modelState == SLIDE_T_ACTIVATED) {
            state->state = SLIDE_T_STATE_SLIDING;
            play_sound(SLIDE_T_START_SOUND, gView, 0);
            gSlideSoundVoice = play_sound(-1, &door->pos, 1);
            return;
        }
        return;
    case SLIDE_T_STATE_SLIDING:
        slideStep = (s32) -(gFrameDelta * *(f32 *)0x20337C);
        state->timer -= slideStep;
        if (state->timer >= state->limit) {
            slideStep += state->timer - state->limit;
            state->timer = state->limit;
            state->state = SLIDE_T_STATE_DONE;
            if (gSlideSoundVoice != -1) {
                stop_sound_voice(gSlideSoundVoice);
                gSlideSoundVoice = -1;
            }
        }
        transform_vector((f32)slideStep, 0.0f, 0.0f, &moveVec, door->mtx);
        door->pos.x += moveVec.x;
        door->pos.y += moveVec.y;
        door->pos.z += moveVec.z;
        break;
    }
}
