typedef struct { char pad[0xC]; s16 *idList; } CurrentActorIdList;
extern CurrentActorIdList *gActor;
/**
 * Returns 1 if id appears in the current actor's -1-terminated s16
 * list (at gActor+0xC), else 0. The actor state machine calls it
 * with the actor's +0x16 field after advancing to a target node,
 * to decide whether to enter state 0x15.
 */
s32 current_actor_list_contains_id(s16 id) {
    s16 *entry;
    s16 *list = gActor->idList;
    if (list != 0) {
        entry = list;
        while (1) {
            if (*entry == id) break;
            entry++;
            if (*entry == -1) return 0;
        }
    } else return 0;
    return 1;
}
