extern void *gActor;
void set_current_actor(void);
void restore_current_actor(void);
void force_play_actor_anim(s32, s32);

/**
 * Makes the current actor play animation 3 (0x4B track) after seeding its s16 fields at
 * +0x9E/+0x90/+0x92 and setting flag bits at +0x44/+0x48; then, according to the state byte at +0x38,
 * clears bit 0x80 at +0x44 and plays animation 8 (state 1) or 9 (states 2 and 3, kept as separate
 * branches). Called through a pointer table, with no direct callers in the ROM.
 */
void start_actor_anim_by_state(void) {
    void *__repair_gptr0;
    u8 actorState;
    set_current_actor();
    __repair_gptr0 = gActor;
    ((s16 *)__repair_gptr0)[0x9E / 2] = 0x60;
    ((s16 *)__repair_gptr0)[0x90 / 2] = 0;
    ((s16 *)__repair_gptr0)[0x92 / 2] = 1;
    force_play_actor_anim(3, 0x4B);
    ((s32 *)gActor)[0x44 / 4] |= 0x22088;
    ((s32 *)gActor)[0x48 / 4] |= 0x10;
    if (((u8 *)gActor)[0x38] == 1) {
        ((s32 *)gActor)[0x44 / 4] &= ~0x80;
        force_play_actor_anim(8, 0);
        ((s16 *)gActor)[0x92 / 2] = 0;
    }
    actorState = ((u8 *)gActor)[0x38];
    if (actorState == 2) {
        ((s32 *)gActor)[0x44 / 4] &= ~0x80;
        force_play_actor_anim(9, 0);
        ((s16 *)gActor)[0x92 / 2] = 0;
    }
    if (((u8 *)gActor)[0x38] == 3) {
        ((s32 *)gActor)[0x44 / 4] &= ~0x80;
        force_play_actor_anim(9, 0);
        ((s16 *)gActor)[0x92 / 2] = 0;
    }
    restore_current_actor();
}

