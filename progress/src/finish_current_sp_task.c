void complete_sp_task(void *);

typedef struct SpTaskNode {
    s32 task;
    s32 unk04;
    s32 unk08;
    struct SpTaskNode *next;
    s32 flags; /* 1 = running, 4 = yieldable, 8 = queued */
} SpTaskNode;

typedef struct {
    s32 unk00;
    SpTaskNode *task;
    s32 unk08;
    SpTaskNode *head;
} SpTaskQueueState;

extern SpTaskQueueState gSpTaskState;

/**
 * RSP task dispatch message 0 handler: takes the SP task in gSpTaskState's
 * second slot (+4) out, clears flag bit 2 on it, and completes it (buffer
 * swap / completion message via complete_sp_task).
 */
void finish_current_sp_task(void) {
    SpTaskNode *taskNode;

    taskNode = gSpTaskState.task;
    gSpTaskState.task = NULL;
    taskNode->flags &= ~2;
    complete_sp_task(taskNode);
}
