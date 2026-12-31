typedef struct {
    u8 pad00[0xC];
    s16 *sequenceStart;
    s16 *sequenceCursor;
    u8 pad14[0xE];
    s16 pendingGoalNode;
    u8 pad24[0x24];
    s32 flags48;
    u8 pad4C[3];
    s8 attackPhase;
    u8 pad50[4];
    s8 attackCooldown;
} ResetAttackActor;
extern ResetAttackActor *gActor;
s32 get_actor_weapon_stat_decile(void);

/**
 * Resets the current actor's attack state after a committed attack, when
 * damage interrupts it, or when its goal node changes - unless an attack
 * is already in progress (flags48 bit 0x1000). It clears the node
 * sequence the actor was walking (sequenceStart/sequenceCursor, with
 * pendingGoalNode set to -1), arms the attack cooldown byte to 10 ticks
 * and clears the attack phase byte. If the current weapon's stat decile
 * is 9 or more the sequence start is cleared first; the main reset then
 * stores the same zero again.
 */
void reset_actor_attack_state(void) {
    ResetAttackActor *actor;
    if (!(gActor->flags48 & 0x1000)) {
        if ((u16)get_actor_weapon_stat_decile() < 9) {
        } else {
            gActor->sequenceStart = NULL;
        }
        actor = gActor;
        actor->attackCooldown = 10;
        actor->sequenceStart = NULL;
        actor->pendingGoalNode = -1;
        actor->sequenceCursor = NULL;
        gActor->attackPhase = 0;
    }
}
