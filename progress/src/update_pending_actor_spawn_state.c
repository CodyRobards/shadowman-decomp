extern int flag_is_set(int);
extern unsigned char try_spawn_actor_object(void *);

/**
 * Advances the spawn state word of the actor linked from owner+8 (state pointer at actor+0x6C): while
 * state is 0, sets it to 1 when global flag 0xA2 is clear; when flag 0xA2 is set, tries to spawn the
 * actor object and sets state to 2 on success.
 */
void update_pending_actor_spawn_state(void *owner) {
    char *actor = *(char **)((char *)owner + 8);
    int *spawnState = *(int **)(actor + 0x6C);
    if (*spawnState == 0) {
        if (flag_is_set(0xA2) == 0) {
            *spawnState = 1;
        } else if (try_spawn_actor_object(actor) != 0) {
            *spawnState = 2;
        }
    }
}

