extern char gSpTaskState[];
extern void *D_8004AEC0;

/**
 * Queue a new SP task descriptor handed to the RSP task thread: clear its link word at +0xC, then read
 * the task type through the header pointer at +0. A type-2 task goes into the preferred slot at
 * D_8004AEC0 (gSpTaskState+8, taken first by dequeue_next_sp_task); a type-1 task is linked after the
 * current queued task at gSpTaskState+0xC, or becomes that queued task if the list is empty. Other
 * types are left unqueued. Called from rsp_task_dispatch_loop's default case.
 */
void queue_sp_task_descriptor(void *taskDescriptor) {
    s32 *taskHeader;
    s32 type;
    void **state;

    taskHeader = *(s32 **)taskDescriptor;
    ((s32 *)taskDescriptor)[3] = 0;
    type = *taskHeader;
    if (type == 2) {
        D_8004AEC0 = taskDescriptor;
        return;
    }
    if (type == 1) {
        state = (void **)gSpTaskState;
        if (state[3] != 0) {
            ((void **)state[3])[3] = taskDescriptor;
            return;
        }
        state[3] = taskDescriptor;
    }
}

