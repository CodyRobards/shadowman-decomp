s32 random_next(void);
void set_current_actor(void);
void restore_current_actor(void);
void force_play_actor_anim(s32, s32, void *, ...);
extern ShadowmanActorNode *gActor;

/**
 * Sets up the current actor's teleport behaviour.
 *
 * Sets the teleport range to 0x60, makes the next teleport return home
 * (teleportHome = 1), sets field92, rolls field96 (a small random timer,
 * re-rolled after the animation) and sets the flags44/flags48 bits.
 * Plays animation 3 (0x4B), then for mode 1, 2 or 3 clears flag bit 0x80,
 * replaces it with attack animation 8 (mode 1) or 9 (modes 2 and 3) and
 * clears field92. Called through a behaviour table (no direct callers).
 */
void setup_actor_teleport_behaviour(void) {
    set_current_actor();
    gActor->teleportRange = 0x60;
    gActor->teleportHome = 1;
    gActor->field92 = 1;
    gActor->field96 = (random_next() & 3) + 1;
    gActor->flags44 = gActor->flags44 | 0x22088;
    gActor->flags48 = gActor->flags48 | 0x10;
    force_play_actor_anim(3, 0x4B, gActor);
    gActor->field96 = (random_next() & 3) + 2;
    if (gActor->mode == 1) {
        gActor->flags44 = gActor->flags44 & ~0x80;
        force_play_actor_anim(8, 0, gActor);
        gActor->field92 = 0;
    }
    if (gActor->mode == 2) {
        gActor->flags44 = gActor->flags44 & ~0x80;
        force_play_actor_anim(9, 0, gActor);
        gActor->field92 = 0;
    }
    if (gActor->mode == 3) {
        gActor->flags44 = gActor->flags44 & ~0x80;
        force_play_actor_anim(9, 0, gActor);
        gActor->field92 = 0;
    }
    restore_current_actor();
}
