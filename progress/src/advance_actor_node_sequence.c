/* Actor as seen by advance_actor_node_sequence: a -1-terminated s16 node
 * sequence (sequenceStart/sequenceCursor), the current and pending goal
 * nodes, and the flags word at +0x44. */
typedef struct {
    s32 pad00[3];
    s16 *sequenceStart;
    s16 *sequenceCursor;
    s16 pad14[2];
    s16 goalNode;
    s16 pad1A[4];
    s16 pendingGoalNode;
    s32 pad24[8];
    u32 flags;
} ActorNodeSequenceActor;

extern ActorNodeSequenceActor *gActor;
extern u16 gCameraGoalNode;
void reset_actor_attack_state(void);
void set_actor_state(int);

/**
 * Advances the current actor's node sequence by one entry and makes that
 * entry the actor's goal node. Reaching the -1 terminator wraps back to
 * the start of the sequence; if the first entry is not the current goal
 * node, the attack state is reset and the actor heads for the camera
 * goal node instead (state 4). When the actor is already at its goal
 * node, flag bit 0x8000 is cleared and state 0x10 is entered.
 */
void advance_actor_node_sequence(void)
{
    ActorNodeSequenceActor *actor = gActor;
    s16 *entry;
    s16 *sequenceStart;
    s32 nextNode;
    if (actor->sequenceCursor != 0 && (sequenceStart = actor->sequenceStart) != 0) {
        entry = actor->sequenceCursor;
        if (*entry == -1) {
            entry = sequenceStart;
            actor->sequenceCursor = entry;
            sequenceStart = actor->sequenceStart;
            nextNode = *entry;
            if (actor->goalNode != nextNode) {
                reset_actor_attack_state();
                gActor->pendingGoalNode = gCameraGoalNode;
                gActor->goalNode = gCameraGoalNode;
                set_actor_state(4);
                return;
            }
            actor->sequenceCursor = sequenceStart + 1;
            entry = sequenceStart + 1;
        }
        actor = gActor;
        nextNode = *entry;
        if (actor->goalNode == nextNode) {
            actor->flags &= 0xFFFF7FFF;
            set_actor_state(0x10);
        }
        gActor->pendingGoalNode = nextNode;
        gActor->goalNode = nextNode;
        gActor->sequenceCursor = gActor->sequenceCursor + 1;
    }
}
