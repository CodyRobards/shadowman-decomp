typedef struct { f32 value[3][2]; } HeightGrid;
typedef struct { s32 value[3][2]; } SurfaceGrid;
typedef struct { f32 x, y, z; } Position;

typedef struct {
    s32 phase;
    s32 row;
    s32 timer;
    s32 column;
    s32 nextPhase;
} LiftState;

typedef struct {
    u8 pad0[0x24];
    Position pos;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[8];
    s32 *delay;
    LiftState *state;
    u8 pad70;
    u8 surface;
    u8 pad72[8];
    s16 event;
} LiftActor;

typedef struct {
    u8 pad0[8];
    LiftActor *actor;
} ActorNode;

typedef struct {
    f32 pad0;
    f32 height;
    f32 pad8[2];
    f32 nextHeight;
} ViewHeight;

typedef struct {
    u8 pad0[0xE8];
    f32 height;
} Scene;

extern HeightGrid D_2038E4;
extern SurfaceGrid D_2038FC;
extern u32 D_8002D4B4;
extern s32 gFrameTicks;
extern ViewHeight *gView;
extern s32 D_80072C3C;
extern Scene *gCameraTargets[];
extern LiftActor gCamera;
extern Position gCameraPos;
extern Position gPrevCameraPos;

s32 play_sound(s16, void *, s32);
void stop_sound_voice(s32);
void update_object_rotation_matrix(void *);
void activate_object_and_reset_entity_pool(s32);

/**
 * State machine for an elevator-style platform that carries the player between grid heights. It
 * samples a height/surface table by row and column, moves the platform and the camera together,
 * shifts the view and scene height by the same delta, and plays mechanical sounds while travelling
 * and settling. Phases drive departure, travel, a settle timer and the return to idle.
 */
void update_elevator(ActorNode *node)
{
    HeightGrid heights = D_2038E4;
    SurfaceGrid surfaces = D_2038FC;
    LiftActor *actor = node->actor;
    LiftState *state = actor->state;
    s32 phase = state->phase;
    s32 *delay = actor->delay;
    s32 row;
    s32 ticks;
    s32 ticks_4;
    s32 ticks_3;
    s32 remaining;
    f32 oldHeight;
    f32 newHeight;
    f32 delta;
    LiftActor *player;
    ViewHeight *heightState;

    switch (phase) {
    case 100:
        state->phase = state->nextPhase;
        actor->height = actor->pos.y = heights.value[state->row][state->column];
        actor->surface = surfaces.value[state->row][state->column];
        switch (state->phase) {
        case 1:
            *delay = 4;
            break;
        case 3:
            D_80072C3C = 0;
            *delay = 0;
            break;
        }
        update_object_rotation_matrix(actor);
        break;

    case 0:
        row = actor->event;
        state->phase = 1;
        state->column = 0;
        state->row = row;
        actor->pos.y = heights.value[row][0];
        actor->event = 0;
        break;

    case 1:
        if (actor->event == 3) {
            switch (D_8002D4B4) {
    case 1:
        state->column = 0;
        actor->pos.y = heights.value[state->row][0];
        actor->surface = surfaces.value[state->row][state->column];
        *delay = 4;
        break;

    case 2:
        state->column = phase;
        actor->pos.y = heights.value[state->row][1];
        actor->surface = surfaces.value[state->row][state->column];
        *delay = 4;
        break;

    case 3:
        state->column = phase;
        state->phase = 2;
        play_sound(0x15D, &gCameraPos, 0);
        break;

    case 4:
        state->column = 0;
        state->phase = 2;
        play_sound(0x15D, &gCameraPos, 0);
        break;

}
            actor->event = 0;
        }
        break;

    case 2:
        ticks = *delay;
        if (ticks > 0) {
            *delay = ticks - 1;
            break;
        }
        player = &gCamera;
        oldHeight = actor->pos.y;
        newHeight = heights.value[state->row][state->column];
        actor->pos.y = newHeight;
        delta = newHeight - oldHeight;
        player->pos.y += delta;
        gPrevCameraPos = player->pos;
        heightState = gView;
        heightState->height = heightState->nextHeight += delta;
        gCameraTargets[0]->height += delta;
        state->phase = 3;
        state->timer = 0x15E;
        player->surface = surfaces.value[state->row][state->column];
        actor->surface = surfaces.value[state->row][state->column];
        activate_object_and_reset_entity_pool(surfaces.value[state->row][state->column]);
        play_sound(0x162, &player->pos, 0);
        D_80072C3C = play_sound(0x160, &player->pos, 1);
        break;

    case 3:
        ticks_3 = state->timer;
        if (ticks_3 > 0) {
            remaining = ticks_3 - gFrameTicks;
            state->timer = remaining;
            if (ticks_3 >= 0x15 && remaining < 0x15) {
                stop_sound_voice(D_80072C3C);
                play_sound(0x163, &gCameraPos, 0);
            } else if (D_80072C3C == 0) {
                D_80072C3C = play_sound(0x160, &gCameraPos, 1);
            }
        } else {
            state->phase = 4;
        }
        break;

    case 4:
        ticks_4 = *delay;
        if (ticks_4 < 4) {
            *delay = ticks_4 + 1;
        } else {
            actor->event = 0;
            state->phase = 1;
            play_sound(0x161, &gCameraPos, 0);
        }
        break;
    }
}
