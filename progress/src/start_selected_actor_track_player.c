typedef struct {
    s32 mode;
} TrackPlayer4938C;

typedef struct {
    u8 pad00[0x6C];
    TrackPlayer4938C *player;
} Actor4938C;

typedef struct {
    s32 mode;
    s32 active;
    s32 selection;
    Actor4938C *actors[2];
} ActorPairState4938C;

typedef struct {
    u8 pad00[8];
    Actor4938C *actor;
} Object4938C;

extern ActorPairState4938C *gActorPairStatePtr;
extern s32 flag_is_set(s32);
extern void queue_random_sound(void);
extern void play_sound(s32, void *, s32);

/**
 * Companion to update_paired_actor_sequence's paired-actor handling. If flag 0xA7 is
 * clear, just queue a random sound and return. Otherwise, when this
 * actor is the currently active member of the pair (actors[active])
 * and the pair state is in mode 1, start its idle track player
 * (player->mode = 1) and play sound 0x15E at the actor's position
 * (+0x24).
 */
void start_selected_actor_track_player(Object4938C *object) {
    ActorPairState4938C *state;
    Actor4938C *actor;
    TrackPlayer4938C *player;

    if (flag_is_set(0xA7) == 0) {
        queue_random_sound();
        return;
    }
    state = gActorPairStatePtr;
    actor = object->actor;
    player = actor->player;
    if (actor == state->actors[0]) {
        if (state->mode == 1 && state->active == 0 && player->mode == 0) {
            player->mode = state->mode;
            play_sound(0x15E, (char *)actor + 0x24, 0);
        }
    } else if (actor == state->actors[1]) {
        if (state->mode == 1 && state->active == state->mode && player->mode == 0) {
            player->mode = state->active;
            play_sound(0x15E, (char *)actor + 0x24, 0);
        }
    }
}
