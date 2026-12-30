/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 alLink(void *, void *);                     /* extern */
s32 alUnlink(void *);                           /* extern */
s32 set_interrupt_mask(s32);                             /* extern */

/* One node of the timed event queue (queue_timed_event): free list head at
 * queue+0, time-sorted list head at queue+8; time is the delay after the
 * previous node; event is the 16-byte payload whose first s16 is its type. */
typedef struct TimedEventNode TimedEventNode;
struct TimedEventNode {
    TimedEventNode *next;
    TimedEventNode **prev;
    s32 time;
    u8 event[0x10];
};

typedef struct {
    TimedEventNode *freeHead;
    u8 pad04[4];
    TimedEventNode *first;
} TimedEventQueue;

/**
 * Discards every queued timed event whose type (the first s16 of its
 * payload) matches eventType. Each flushed node's delay is added to the
 * following node's delay so the remaining events keep their timing, then
 * the node is unlinked from the time-sorted list and linked onto the
 * queue's free list. Runs with interrupts masked.
 */
void alEvtqFlushType(TimedEventQueue *queue, s16 eventType) {
    s32 savedInterruptMask;
    TimedEventNode *nextEvent;
    TimedEventNode *event;

    savedInterruptMask = set_interrupt_mask(1);
    event = queue->first;
    if (event != NULL) {
        do {
            nextEvent = event->next;
            if ((*(s16 *)event->event) == eventType) {
                if (nextEvent != NULL) {
                    nextEvent->time = nextEvent->time + event->time;
                }
                alUnlink(event);
                alLink(event, queue);
            }
            event = nextEvent;
        } while (event != NULL);
    }
    set_interrupt_mask(savedInterruptMask);
}
