typedef struct { char pad[0x16]; s16 state; s32 retireFlag; } S;
s32 move_node_to_list_tail();
extern s32 gImmediateRetireListHead;
extern s32 gDestroyQueueNextHead;

/**
 * retire_actor — take an actor out of play: set its state (+0x16) to 0x10
 * (retiring) and link its node at the tail of the immediate-retire list
 * when retireFlag (+0x18) is 1, otherwise at the tail of the destroy
 * queue. Called when actors burst/shatter or are superseded by a new one.
 */
void retire_actor(S *actor) {
    s32 listHead;
    actor->state = 0x10;
    if (actor->retireFlag == 1) {
        listHead = gImmediateRetireListHead;
    } else {
        listHead = gDestroyQueueNextHead;
    }
    move_node_to_list_tail(actor, listHead);
}
