/* adapted from similar verified C in __osDequeueThread in PENNY RACERS (matched) */
/* identical to unlink_thread_from_queue in V-RALLY-PAL (local match library) (matched) */
/* identical to unlink_thread_from_queue in V-RALLY (matched) */

/**
 * Remove a thread from a singly-linked queue: walk the list starting at *link, and when the
 * thread to remove is found, splice it out by copying its successor (its first word) into the
 * link slot that pointed at it. Callers (set_thread_priority, stop_thread) pass the thread's
 * queue link field from offset 8 and the thread itself; a thread that is not queued is a no-op.
 */
void unlink_thread_from_queue(void **link, void *thread) {
    void *node = *link;

    while (node != NULL) {
        if (node == thread) {
            *link = *(void **)node;
            return;
        }
        link = (void **)node;
        node = *(void **)node;
    }
}
