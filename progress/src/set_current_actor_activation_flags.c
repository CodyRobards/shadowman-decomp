extern ShadowmanActorNode *gActor;
void set_current_actor(void);
void restore_current_actor(void);

/**
 * Activate the current actor's flags: between set_current_actor and
 * restore_current_actor, OR 0x22088 into flags44 and bit 0x10 into
 * flags48 on the current actor node (gActor). The same flag pair set
 * by the teleport setup helpers, without their teleportHome toggle.
 */
void set_current_actor_activation_flags(void) {
    set_current_actor();
    gActor->flags44 |= 0x22088;
    gActor->flags48 |= 0x10;
    restore_current_actor();
}
