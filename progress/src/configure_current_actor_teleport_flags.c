extern ShadowmanActorNode *gActor;
void set_current_actor(void);
void restore_current_actor(void);

/**
 * Configure the current actor on activation: clear its teleport-home
 * toggle, set flags44/flags48 bits, then restore teleport-home only
 * for mode-1 actors (so their next teleport returns home instead of
 * landing at a random spot).
 */
void configure_current_actor_teleport_flags(void) {
    ShadowmanActorNode *actor;
    u8 actorMode;
    set_current_actor();
    actor = gActor;
    actor->teleportHome = 0;
    actor->flags44 |= 0x22088;
    actor->flags48 |= 0x10;
    actorMode = actor->mode;
    if (actorMode == 1) {
        actor->teleportHome = actorMode;
    }
    restore_current_actor();
}
