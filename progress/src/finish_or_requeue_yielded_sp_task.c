s32 complete_sp_task(void *);
s32 sp_task_yielded(s32);

typedef struct SpTaskNode {
    s32 task;
    s32 unk04;
    s32 unk08;
    struct SpTaskNode *next;
    s32 flags; /* 1 = running, 4 = yieldable, 8 = queued */
} SpTaskNode;

typedef struct {
    SpTaskNode *cur;
    s32 unk04;
    s32 unk08;
    SpTaskNode *head;
} SpTaskQueueState;

extern SpTaskQueueState gSpTaskState;
extern SpTaskNode *gQueuedSpTaskHead;

/**
 * Handles the current SP task at the end of its frame (RSP dispatch message 1):
 * takes the current task out of gSpTaskState; if it is yieldable (flags & 4)
 * and the hardware reports it yielded, clears the yieldable bit, sets the
 * queued bit (8) and pushes it back at the head of the queued-task list so it
 * runs again later. Otherwise clears the running bit (1) and completes the
 * task (buffer swap / completion message, per complete_sp_task).
 */
void finish_or_requeue_yielded_sp_task(void) {
    SpTaskNode *node;

    node = gSpTaskState.cur;
    gSpTaskState.cur = 0;
    if ((node->flags & 4) && sp_task_yielded(node->task) != 0) {
        node->flags = (node->flags & ~4) | 8;
        if (gSpTaskState.head != 0) {
            node->next = gSpTaskState.head;
        } else {
            node->next = 0;
        }
        gQueuedSpTaskHead = node;
    } else {
        node->flags &= ~1;
        complete_sp_task(node);
    }
}
