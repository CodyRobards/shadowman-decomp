void alLink(void *, void *);
void alUnlink(void *);
void copy_bytes(u8 *, u8 *, s32);
s32 set_interrupt_mask(s32);

/* One node of the timed event queue, taken from the free list at queue+0,
 * unlinked, filled and linked into the time-sorted list at queue+8:
 *   next   next node in whichever list currently holds this node
 *   prev   address of the link slot that points at this node (alLink/alUnlink)
 *   time   delay this node fires after the previous node's time; the queue
 *          walk subtracts each node's time from the remaining delay
 *   event  the 16-byte event payload copied in by queue_timed_event */
typedef struct TimedEventNode TimedEventNode;
struct TimedEventNode {
    TimedEventNode *next;
    TimedEventNode **prev;
    s32 time;
    u8 event[0x10];
};

/* Timed event queue: free-node list head at +0, time-sorted list head at +8
 * (fields past +8 are used by the flush/remove helpers). */
typedef struct {
    TimedEventNode *freeHead;
    u8 pad04[4];
    TimedEventNode *first;
} TimedEventQueue;

/**
 * Takes a node from the queue's free list, copies the 16-byte event payload into it and
 * links it into the time-sorted list at the position matching its delay: each queued node's
 * time is a delta, so the walk subtracts node times from the remaining delay and splits the
 * delta of the node it inserts before. A delay of 0x7FFFFFFF instead appends the node with
 * time 0. Runs with interrupts masked and does nothing if the free list is empty.
 */
void queue_timed_event(TimedEventQueue *queue, u8 *eventData, s32 delay) {
    TimedEventNode *node;
    TimedEventNode **link;
    TimedEventNode *next;
    s32 delayIsMax;
    s32 oldMask;

    delayIsMax = 0;
    oldMask = set_interrupt_mask(1);
    node = queue->freeHead;
    if (node == 0) {
        set_interrupt_mask(oldMask);
        return;
    }
    alUnlink(node);
    delayIsMax = 0;
    copy_bytes(eventData, node->event, 0x10);
    if (delay == 0x7FFFFFFF) {
        delayIsMax = -1;
    }
    link = &queue->first;
    if (link != 0) do {
        next = *link;
        if (next == 0) {
            if (delayIsMax != 0) {
                node->time = 0;
            } else {
                node->time = delay;
            }
            alLink(node, link);
            break;
        }
        if (delay < next->time) {
            node->time = delay;
            next->time -= delay;
            alLink(node, link);
            break;
        }
        delay -= next->time;
        link = &next->next;
    } while (link != 0);
    set_interrupt_mask(oldMask);
}
