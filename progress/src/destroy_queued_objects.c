typedef struct N { struct N *next; } N;
void destroy_object_node(void *);
extern s32 gFrameCounters[];
extern N *gDestroyQueueCurrentHead;
extern N *gDestroyQueueNextHead;

/**
 * Runs on ticked frames (gFrameCounters[1] != 0) from run_frame_updates: destroys every queued object
 * node in the current destroy queue except the head node and the final node (destroy_object_node frees
 * each node's object and unlinks it), then swaps the current/next queue heads so the other queue
 * becomes current. The next queue collects objects queued for destruction during the frame.
 */
void destroy_queued_objects(void) {
    N *listNode;
    N *nodeToDestroy;
    N *nextNode;

    if (gFrameCounters[1] != 0) {
        listNode = gDestroyQueueCurrentHead;
        if ((nodeToDestroy = listNode->next) != 0) {
            for (listNode = nodeToDestroy; listNode->next != 0; listNode = nextNode) {
                nodeToDestroy = listNode;
                nextNode = nodeToDestroy->next;
                destroy_object_node(nodeToDestroy);
            }
        }
        listNode = gDestroyQueueCurrentHead;
        gDestroyQueueCurrentHead = gDestroyQueueNextHead;
        gDestroyQueueNextHead = listNode;
    }
}

