typedef struct E { int a; int b; int c; int d; int e; } E;
extern void debug_trace_stub(void *);
extern void reset_node_allocator(void);
extern s32 create_list_head(void);
extern char D_20A124[];
extern E gObjectTypeTable[];
extern int gActorSlots[];
extern s32 gImmediateRetireListHead, gDestroyQueueCurrentHead, gDestroyQueueNextHead, gLevelObjectListHead;

/**
 * Called from reset_state_and_start_level on level (re)start. Discards the linked-node pool, creates
 * fresh list heads for the level-object, immediate-retire and double-buffered destroy-queue lists,
 * clears two actor-slot words, and zeroes fields c and d of all 20 object-type entries.
 */
void reset_actor_lists_and_object_types(void) {
    s32 objectTypeIndex;
    debug_trace_stub(D_20A124);
    reset_node_allocator();
    gLevelObjectListHead = create_list_head();
    gDestroyQueueNextHead = create_list_head();
    gDestroyQueueCurrentHead = create_list_head();
    gImmediateRetireListHead = create_list_head();
    gActorSlots[0] = 0;
    gActorSlots[4] = 0;
    for (objectTypeIndex = 0; objectTypeIndex < 20; objectTypeIndex++) {
        gObjectTypeTable[objectTypeIndex].c = 0;
        gObjectTypeTable[objectTypeIndex].d = 0;
    }
}

