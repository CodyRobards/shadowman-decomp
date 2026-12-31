/**
 * update_sliding_door_z - state machine for a sliding door/platform that
 * moves along its local Z axis (the sibling at 0x8024F920 slides along X).
 *
 * States: 0 = initialise travel limit from the info record, 1 = wait for
 * story flag 0x9C, 3 = wait until the camera is near, then play sound
 * 0x1C4 and slide one way (4), 5 = wait until the camera has moved away,
 * then slide back (6) with sound 0x1C3 at the end, back to 3. Outside
 * states 1 and 3 the nearby actors are sent to this object's node.
 */
typedef struct { f32 x, y, z; } SlidingVec3;
typedef struct { u8 pad0[0x12]; u16 travelAmount; } SlidingDoorInfo;
typedef struct { s32 state; u8 pad4[0x18]; s32 timer; s32 limit; } SlidingDoorState;
typedef struct { u8 pad0[0x24]; SlidingVec3 pos; u8 pad30[4]; u8 mtx[0x30]; SlidingDoorInfo *info; u8 pad68[4]; SlidingDoorState *stateBlock; } SlidingDoor;
typedef struct { u8 pad0[8]; SlidingDoor *door; } SlidingDoorEntry;
s32 send_nearby_actors_to_node(void *, f32);
s32 flag_is_set(s32);
f32 distance_between_points(void *, void *);
s32 play_sound(s16, void *, s32);
void transform_vector(f32, f32, f32, void *, void *);
extern u8 gCameraPos[];

#define SLIDE_STATE_INIT    0
#define SLIDE_STATE_WAIT_FLAG 1
#define SLIDE_STATE_WAIT_NEAR 3
#define SLIDE_STATE_SLIDING_OUT 4
#define SLIDE_STATE_WAIT_FAR  5
#define SLIDE_STATE_SLIDING_BACK 6
#define SLIDE_TRIGGER_FLAG  0x9C
#define SLIDE_OPEN_SOUND    0x1C4
#define SLIDE_CLOSE_SOUND   0x1C3

void update_sliding_door_z(SlidingDoorEntry *entry) {
    SlidingDoor *door = entry->door;
    SlidingDoorState *state = door->stateBlock;
    SlidingVec3 moveVec;
    s32 slideStep;

    if (state->state != SLIDE_STATE_WAIT_FLAG && state->state != SLIDE_STATE_WAIT_NEAR) {
        send_nearby_actors_to_node(door, 40000.0f);
    }
    switch ((u32)state->state) {
    case SLIDE_STATE_INIT:
        state->limit = door->info->travelAmount;
        state->timer = 0;
        state->state = SLIDE_STATE_WAIT_FLAG;
        break;
    case SLIDE_STATE_WAIT_FLAG:
        if (flag_is_set(SLIDE_TRIGGER_FLAG)) {
            state->state = SLIDE_STATE_WAIT_NEAR;
        }
        break;
    case SLIDE_STATE_WAIT_NEAR:
        if (distance_between_points(gCameraPos, &door->pos) < *(f32 *)0x20315C) {
            state->timer = 0;
            state->state = SLIDE_STATE_SLIDING_OUT;
            play_sound(SLIDE_OPEN_SOUND, &door->pos, 0);
        }
        break;
    case SLIDE_STATE_SLIDING_OUT:
        slideStep = -(gFrameDelta * *(f32 *)0x203160);
        state->timer -= slideStep;
        if (state->timer >= state->limit) {
            slideStep += state->timer - state->limit;
            state->timer = state->limit;
            state->state = SLIDE_STATE_WAIT_FAR;
        }
        transform_vector(0.0f, 0.0f, (f32)slideStep, &moveVec, door->mtx);
        door->pos.x += moveVec.x;
        door->pos.y += moveVec.y;
        door->pos.z += moveVec.z;
        break;
    case SLIDE_STATE_WAIT_FAR:
        if (*(f32 *)0x203164 < distance_between_points(gCameraPos, &door->pos)) {
            state->timer = 0;
            state->state = SLIDE_STATE_SLIDING_BACK;
        }
        break;
    case SLIDE_STATE_SLIDING_BACK:
        slideStep = -(gFrameDelta * 2.0f);
        state->timer -= slideStep;
        if (state->timer >= state->limit) {
            slideStep += state->timer - state->limit;
            state->timer = state->limit;
            state->state = SLIDE_STATE_WAIT_NEAR;
            play_sound(SLIDE_CLOSE_SOUND, &door->pos, 0);
        }
        transform_vector(0.0f, 0.0f, (f32)-slideStep, &moveVec, door->mtx);
        door->pos.x += moveVec.x;
        door->pos.y += moveVec.y;
        door->pos.z += moveVec.z;
        break;
    }
}
