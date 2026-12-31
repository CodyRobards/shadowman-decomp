typedef struct {
    f32 x, y, z;
} Vec48D18;

typedef struct {
    s32 mode;
    u8 pad04[4];
    void *track;
    f32 time;
    Vec48D18 position, previous;
} TrackPlayer48D18;

typedef struct {
    u8 pad00[4];
    f32 y;
    u8 pad08[0x20];
    f32 height;
    u8 pad2C[0x38];
    u8 *matrix;
    u8 pad68[4];
    TrackPlayer48D18 *player;
    u8 pad70;
    s8 listIndex;
    u8 pad72[8];
    s16 trigger, enabled;
} Actor48D18;

typedef struct Entry48D18 {
    struct Entry48D18 *next;
    u8 pad04[4];
    Actor48D18 *actor;
    u8 pad0C[8];
    s16 id;
    u8 pad16[2];
    s32 type;
} Entry48D18;

typedef struct {
    s32 mode, active, selection;
    Actor48D18 *actors[2];
    Actor48D18 *owner;
} State48D18;

typedef struct {
    u8 pad00[8];
    Actor48D18 *actor;
} Object48D18;

extern State48D18 D_80073330;
extern State48D18 *gActorPairStatePtr;
extern Entry48D18 ***gObjectListHeads;
extern u8 D_8002DC50, gFreezeUpdates;
extern u32 D_8002D4B0;
extern void *volatile D_8003001C, *volatile D_80030030;
extern s32 D_80072C20;
extern u8 gCameraMotion[], gCamera[], gCameraPos[];

s32 play_sound(s16, s32, s32);
void stop_sound_voice(s32);
void sample_anim_track(void *, f32, Vec48D18 *);
void compute_shape_bounds(void *, void *);
void update_object_rotation_matrix(Actor48D18 *);
void start_motion(void *, void *, s32, s32, s32, s32);
void queue_camera_shot_for_flagged_entry(Object48D18 *);
void queue_random_sound(void);
s32 flag_is_set(s32);
s32 find_level_spawn_arg(void *);
void set_level_spawn_arg_at(void *, s32);
void reload_current_scene(void);
void start_level_entry(s32);

#define ACTOR_POS(actor) ((u8 *)(actor) + 0x24)

static inline f32 endTime48D18(void) {
    u8 *root = *(u8 **)0x2080BC;
    u8 *data = *(u8 **)(root + 0x24);
    u8 *track = *(u8 **)(data + 0x10);
    return (f32)(*(u16 *)(track + 8) - 10);
}

static inline void startTrack48D18(State48D18 *state, TrackPlayer48D18 *player,
                                  s32 selection, void *track, Object48D18 *object) {
    *(volatile s32 *)&state->selection = selection;
    *(volatile s32 *)&D_80073330.mode = 2;
    *(volatile f32 *)&player->time = 0.0f;
    player->track = track;
    *(volatile s32 *)&player->mode = 2;
    sample_anim_track(player->track, player->time, &player->position);
    player->previous = player->position;
    queue_camera_shot_for_flagged_entry(object);
}

/**
 * Drives the paired-actor (id 0x1B2) sequence set up at level load for levels 1 and 17: in mode 0 it
 * finds the two type-2 pair actors and height-sorts them; in mode 1 it reacts to the actor trigger by
 * starting the selected animation track with its sounds and camera motion (or a level entry and scene
 * reload for cases 3/4); in mode 2 it advances the track until it ends, then stops the looping sound.
 */
void update_paired_actor_sequence(Object48D18 *object) {
    State48D18 *state = &D_80073330;
    Actor48D18 *actor = object->actor;
    TrackPlayer48D18 *player = actor->player;
    s32 i;
s32 __repair_phase_i;
    s32 trigger;
    s32 soundHandle;
    s32 selection;
    u8 *actorPosCase1;
    u8 *actorPosCase2;
    u8 *actorPosCase3;
u8 *__repair_phase_position;
    Actor48D18 *firstPairActor;
    Actor48D18 *listedPairActor;
    Actor48D18 *pairActor;
    Entry48D18 *entry;

    s32 mode;

    if (gFreezeUpdates != 0) {
        s16 trig = actor->trigger;
        if (trig == 1) {
            if (state != NULL) {
                D_80073330.mode = trig;
                state->active = state->selection;
            }
            actor->trigger = 0;
            if (D_8002DC50 != 0) {
                reload_current_scene();
                D_8002DC50 = 0;
            }
            play_sound(0x163, (s32)ACTOR_POS(actor), 0);
            stop_sound_voice(D_80072C20);
        }
        return;
    }

    mode = D_80073330.mode;
    if (mode == 1) goto modeOne;
    if (mode == 0) goto modeZero;
    i = 0;
    if (mode == 2) goto modeTwo;
    return;
modeZero:
        entry = *gObjectListHeads[actor->listIndex];
        __repair_phase_i = 0;
        while (entry != NULL) {
            if (__repair_phase_i >= 2) {
                break;
            }
            if (entry->type == 2) {
                listedPairActor = entry->actor;
                if (entry->id == 0x1B2 && listedPairActor->enabled == 1) {
                    state->actors[__repair_phase_i] = listedPairActor;
                    __repair_phase_i++;
                }
            }
            entry = entry->next;
        }
        firstPairActor = state->actors[0];
        if (firstPairActor->height > state->actors[1]->height) {
            state->actors[0] = state->actors[1];
            state->actors[1] = firstPairActor;
        }
        if ((u32)(find_level_spawn_arg(ACTOR_POS(state->actors[0])) + 1) < 2U) {
            state->selection = 0;
            state->active = 0;
            state->mode = 1;
            set_level_spawn_arg_at(ACTOR_POS(state->actors[0]), 0);
            state->owner = actor;
        } else {
            player->time = endTime48D18();
            state->selection = 1;
            state->active = 1;
            state->mode = 1;
            state->owner = actor;
            sample_anim_track(player->track, player->time, &player->position);
            player->previous = player->position;
            actor->height += player->position.y;
            actor->y += player->position.y;
            update_object_rotation_matrix(actor);
            compute_shape_bounds(actor->matrix, actor->matrix + 0xC);
        }
        gActorPairStatePtr = state;
        return;

modeOne:
        trigger = actor->trigger;
        if (trigger != D_80073330.mode) {
            return;
        }
        if (flag_is_set(0xA7) == 0) {
            if (D_8002D4B0 - 1 < 2U) {
                play_sound(0x156, (s32)gCameraPos, 0);
            }
            queue_random_sound();
            actor->trigger = 0;
            return;
        }
        switch (D_8002D4B0) {
        case 1:
            play_sound(0x156, (s32)gCameraPos, 0);
            if (state->active == trigger) {
                startTrack48D18(state, player, 0, D_80030030, object);
                actorPosCase1 = ACTOR_POS(actor);
                play_sound(0x162, (s32)actorPosCase1, 0);
            soundHandle = play_sound(0x160, (s32)actorPosCase1, 1);
            selection = 0; 
            D_80072C20 = soundHandle;
            set_level_spawn_arg_at(ACTOR_POS(state->actors[0]), selection);
            break;
            }
            if (state->actors[0]->player->mode == 0) {
                state->actors[0]->player->mode = trigger;
                play_sound(0x15E, (s32)ACTOR_POS(state->actors[0]), 0);
            }
            break;

        case 2:
            play_sound(0x156, (s32)gCameraPos, 0);
            if (state->active == 0) {
                startTrack48D18(state, player, trigger, D_8003001C, object);
                actorPosCase2 = ACTOR_POS(actor);
                play_sound(0x162, (s32)actorPosCase2, 0);
                soundHandle = play_sound(0x160, (s32)actorPosCase2, 1);
                selection = 1;
                D_80072C20 = soundHandle;
            set_level_spawn_arg_at(ACTOR_POS(state->actors[0]), selection);
            break;
            }
            if (state->actors[1]->player->mode == 0) {
                state->actors[1]->player->mode = trigger;
                play_sound(0x15E, (s32)ACTOR_POS(state->actors[1]), 0);
            }
            break;

        case 3:
            startTrack48D18(state, player, trigger, D_8003001C, object);
            start_level_entry(5);
            actorPosCase3 = ACTOR_POS(actor);
            D_8002DC50 = trigger;
            play_sound(0x162, (s32)actorPosCase3, 0);
            soundHandle = play_sound(0x160, (s32)actorPosCase3, 1);
            selection = 1;
            D_80072C20 = soundHandle;
            set_level_spawn_arg_at(ACTOR_POS(state->actors[0]), selection);
            break;

        case 4:
            startTrack48D18(state, player, 0, D_80030030, object);
            start_level_entry(6);
            __repair_phase_position = ACTOR_POS(actor);
            D_8002DC50 = trigger; 
            play_sound(0x162, (s32)__repair_phase_position, 0);
            soundHandle = play_sound(0x160, (s32)__repair_phase_position, 1);
            selection = 0; 
            D_80072C20 = soundHandle;
            set_level_spawn_arg_at(ACTOR_POS(state->actors[0]), selection);
            break;
        }
        actor->trigger = 0;
        return;

modeTwo:
        for (; i < 2; i++) {
            pairActor = *((state->actors) + i);
            if ((u32)(pairActor->player->mode - 1) < 2U) {
                pairActor->player->mode = 3;
                play_sound(0x15D, (s32)ACTOR_POS(*((state->actors) + i)), 0);
                start_motion(gCamera, gCameraMotion, 0, 10, 40, 2);
            }
        }
        if (endTime48D18() <= player->time) {
            state->mode = 1;
            state->active = state->selection;
            actor->trigger = 0;
finish:
            if (D_8002DC50 != 0) {
                reload_current_scene();
                D_8002DC50 = 0;
            }
            play_sound(0x163, (s32)ACTOR_POS(actor), 0);
            stop_sound_voice(D_80072C20);
        }
}


