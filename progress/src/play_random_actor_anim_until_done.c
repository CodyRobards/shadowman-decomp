s32 random_next(void);
void set_actor_state(s32);
void force_play_actor_anim(s16, s16);
void set_state_if_anim_done(s32);
extern void *gActor;

/**
 * Plays a randomly chosen animation from the caller's table (animCount pairs
 * of s16s at animTable) and moves the actor to nextState when it finishes.
 * If the actor is not in the forced-animation mode (flag 0x80000 clear at
 * +0x44) it instead switches state immediately; a count below 2 always
 * picks entry 0.
 */
void play_random_actor_anim_until_done(s32 nextState, s32 animTable, s32 animCount) {
    u16 choice;
    void *entry;

    if (!(*(s32 *)((s8 *)gActor + 0x44) & 0x80000)) {
        *(s8 *)((s8 *)gActor + 0x54) = 10;
        *(s8 *)((s8 *)gActor + 0x3C) = 2;
        set_actor_state(nextState & 0xFF);
        goto done;
    }
    if (*(s8 *)((s8 *)gActor + 0x54) != 10) {
        choice = 0;
        if ((u32)(animCount & 0xFF) >= 2U) {
            u8 count = animCount & 0xFF;
            u32 div = count * 100;
            choice = ((u32)(u16)((s32)random_next() % (s32)(div - 1))) / 100U;
        }
        entry = (void *)(((choice & 0xFFFF) * 4) + animTable);
        force_play_actor_anim(*(s16 *)((s8 *)entry), *(s16 *)((s8 *)entry + 2));
        *(s8 *)((s8 *)gActor + 0x54) = 10;
        *(s8 *)((s8 *)gActor + 0x3C) = 2;
    }
    do { set_state_if_anim_done(nextState & 0xFF); } while (0);
done:;
}
