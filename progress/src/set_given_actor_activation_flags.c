/* Actor entry passed to set_current_actor: its actor node (+0x6C) becomes
 * gActor, and the entry itself becomes gBody. */
typedef struct {
    u8 pad00[0x6C];
    ShadowmanActorNode *actor;
} CurrentActorEntry;

void set_current_actor(char *actorEntry); /* matched callee */
void restore_current_actor(void); /* matched callee */
extern ShadowmanActorNode *gActor;

/**
 * Temporarily make the given entry's actor the current actor, set the
 * activation bits 0x22088 in its flags44 word, then restore the
 * previously current actor. The same flag bits set by
 * set_current_actor_activation_flags (which needs no entry argument)
 * and by switch_to_actor_and_force_play_anim0 (which also force-plays
 * animation 0). Reached only through a pointer/table; no direct
 * callers are known.
 */
void set_given_actor_activation_flags(CurrentActorEntry *actorEntry)
{
    set_current_actor((char *)actorEntry);
    gActor->flags44 |= 0x22088;
    restore_current_actor();
}
