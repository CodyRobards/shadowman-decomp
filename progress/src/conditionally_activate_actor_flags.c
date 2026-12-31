void set_actor_active_flags(ShadowmanActorNode *actor);

/**
 * Conditionally activates an actor's flags44 activation bits. If the
 * actor's flags48 bit 0x100 is clear, only sets flags44 bits 0x10000000
 * and 0x10000 (the bits set_actor_active_flags clears again); otherwise
 * runs the full activation in set_actor_active_flags on this actor.
 * Called by load_object_records for kind-2 record owners and by
 * reset_selected_actor for the current actor.
 */
void conditionally_activate_actor_flags(ShadowmanActorNode *actor) {
    if (!(actor->flags48 & 0x100)) {
        actor->flags44 |= 0x10000000;
        actor->flags44 |= 0x10000;
    } else {
        set_actor_active_flags(actor);
    }
}
