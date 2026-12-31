typedef struct {
    f32 x, y, z;
} Vec50;

typedef struct {
    u32 state;
    s32 slots[8];
    u8 pad24[0x60];
    s32 timer;
    Vec50 saved;
} State50;

typedef struct {
    u8 pad00[0xC];
    Vec50 velocity;
    u8 pad18[0xC];
    Vec50 position;
    u8 pad30[0x38];
    s32 *selection;
    State50 *state;
    u8 pad70[0xA];
    s16 selected;
} Entity50;

typedef struct {
    u8 pad00[8];
    Entity50 *entity;
} Actor50;

typedef struct {
    s32 level, area, alternate;
} Entry50;

typedef struct {
    Entry50 entries[4];
} Table50;

extern Table50 D_20321C;
extern Vec50 D_8002DCC8[];
extern Entity50 gCamera;
extern Vec50 gMode1Camera;
extern State50 *D_80072D10;
extern s32 gLevelId, gPreviousLevelId, D_8002D4B0, gCameraSnapFrames, gCameraSlotCounter, gSavedCameraSlotCounter;
extern s8 gAreaId;
extern struct { s32 mode, area; } D_800458F0;
extern s32 gFrameTicks;
extern void *D_80072C48;
extern void update_active_camera(void);
extern void snapshot_transition_actors(Entity50 *, State50 *);
extern void restore_snapshot_actor_positions(Entity50 *, State50 *);
extern void start_level_entry(s32);
extern s32 play_sound(s16, Vec50 *, s32);
extern void *play_sound_at(Vec50 *, s32, u16);
extern void stop_sound(void *);
extern void reload_current_scene(void);

/**
 * Slides the camera into a level transition on levels 6, 7, 8 and 10: state 1 waits for the camera
 * slot selection, state 4 snapshots the actors and starts the level entry, state 2 coasts with the
 * saved velocity clamped to the ROM limits, and state 3 (arriving from the matching previous
 * level/area) springs the camera back to its saved position until its velocity settles, then restores
 * the actors, stops the transition sound and reloads the scene.
 */
void update_camera_level_transition_slide(Actor50 *arg0) {
    Table50 table = D_20321C;
    Entity50 *entity = arg0->entity;
    State50 *state = entity->state;
    s32 *selection = entity->selection;
    s32 index = -1;
    s32 i;
    s32 ticks;
    s32 mode;
    f32 x;
    f32 z;
    f32 afterDistSq;
    f32 min;
f32 __repair_phase_min;
    f32 max;
    f32 springScale;
    f32 arrivalRadiusSq;
    f64 velocityEpsilon;

    switch (gLevelId) {
    case 6: index = 0; break;
    case 7: index = 1; break;
    case 8: index = 2; break;
    case 10: index = 3; break;
    }

    if (index == -1)
        return;
    if (D_800458F0.mode == 1 && D_800458F0.area != table.entries[index].area &&
        D_800458F0.area != table.entries[index].alternate)
        return;

    if (state->state == 0) {
        D_80072D10 = state;
        if (gPreviousLevelId == table.entries[index].level &&
            gAreaId == table.entries[index].area) {
            state->state = 3;
            state->timer = 0;
        } else {
            state->state = 1;
        }
        *selection = 0;
    }
    switch (state->state) {
    case 1:
        index = entity->selected;
        if (index == state->state) {
            if (gCameraSlotCounter < 3) {
                gCameraSnapFrames = index;
                gSavedCameraSlotCounter = gCameraSlotCounter;
                gCameraSlotCounter = 5;
                update_active_camera();
            }
            if (D_8002D4B0 == 2) {
                state->timer = 20;
                state->state = 4;
                if (gCameraSlotCounter < 3) {
                    gCameraSnapFrames = index;
                    gSavedCameraSlotCounter = gCameraSlotCounter;
                    gCameraSlotCounter = 5;
                    update_active_camera();
                }
                *selection = index;
                play_sound(0x188, &entity->position, 0);
            }
        }
        return;
    case 4:
        state->timer -= gFrameTicks;
        if (state->timer <= 0) {
            snapshot_transition_actors(entity, state);
            state->state = 2;
            state->saved = D_8002DCC8[index];
            start_level_entry(0);
            entity->selected = 0;
            play_sound(0x186, &entity->position, 0);
            D_80072C48 = play_sound_at(&entity->position, 0x7F, 0x185);
        }
        return;
    case 2:
        if (gCameraSlotCounter == 5)
            gCameraSlotCounter = gSavedCameraSlotCounter;
        i = 0;
        if (gFrameTicks > 0) {
            min = *(f32 *)0x20324C;
            max = *(f32 *)0x203250;
            do {
                entity->velocity.x += state->saved.x;
                entity->velocity.z += state->saved.z;
                if (entity->velocity.x < min)
                    entity->velocity.x = min;
                else if (max < entity->velocity.x)
                    entity->velocity.x = max;
                if (entity->velocity.z < min)
                    entity->velocity.z = min;
                else if (max < entity->velocity.z)
                    entity->velocity.z = max;
                entity->position.x += entity->velocity.x;
                entity->position.z += entity->velocity.z;
                i++;
            } while (i < gFrameTicks);
        }
        break;
    case 3:
        if (state->timer == 0) {
            snapshot_transition_actors(entity, state);
            mode = gLevelId;
            state->saved = entity->position;
            switch (mode) {
            case 6:
            case 10:
                entity->position.z += *(f32 *)0x203254;
                break;
            case 8:
                entity->position.z -= *(f32 *)0x203258;
                break;
            case 7:
                entity->position.x += *(f32 *)0x20325C;
                break;
            }
            D_80072C48 = play_sound_at(&entity->position, 0x7F, 0x185);
            state->timer = 1;
            return;
        }
        x = state->saved.x - entity->position.x;
        z = state->saved.z - entity->position.z;
        min = x * x;
        min += z * z;
        i = 0;
        if (gFrameTicks > 0) {
            springScale = *(f32 *)0x203260;
            max = *(f32 *)0x203264;
            __repair_phase_min = *(f32 *)0x203268;
            do {
                x = (state->saved.x - entity->position.x) * springScale;
                entity->velocity.x = x;
                if (max < x)
                    entity->velocity.x = max;
                else if (x < __repair_phase_min)
                    entity->velocity.x = __repair_phase_min;
                entity->position.x += entity->velocity.x;
                z = (state->saved.z - entity->position.z) * springScale;
                entity->velocity.z = z;
                if (max < z)
                    entity->velocity.z = max;
                else if (z < __repair_phase_min)
                    entity->velocity.z = __repair_phase_min;
                entity->position.z += entity->velocity.z;
                i++;
            } while (i < gFrameTicks);
        }
        x = state->saved.x - entity->position.x;
        z = state->saved.z - entity->position.z;
        afterDistSq = x * x + z * z;
        arrivalRadiusSq = *(f32 *)0x20326C;
        if (arrivalRadiusSq < min && afterDistSq <= arrivalRadiusSq)
            play_sound(0x187, &entity->position, 0);
        velocityEpsilon = *(f64 *)0x203270;
        if (__builtin_fabs((f64)entity->velocity.z) < velocityEpsilon &&
            __builtin_fabs((f64)entity->velocity.x) < velocityEpsilon) {
            entity->position = state->saved;
            restore_snapshot_actor_positions(entity, state);
            for (i = 7; i >= 0; i--)
                state->slots[i] = 0;
            state->state = 1;
            stop_sound(D_80072C48);
            reload_current_scene();
            gMode1Camera = gCamera.position;
            return;
        }
        break;
    default:
        return;
    }
    restore_snapshot_actor_positions(entity, state);
}
