typedef u64 OSTime;
typedef void *OSMesg;
typedef struct OSMesgQueue_s { void *mtqueue; void *fullqueue; s32 validCount; s32 first; s32 msgCount; OSMesg *msg; } OSMesgQueue;
typedef struct OSTimer_s { struct OSTimer_s *next; struct OSTimer_s *prev; OSTime interval; OSTime value; OSMesgQueue *mq; OSMesg msg; } OSTimer;
extern OSTimer *__osTimerList;
extern u32 __osDisableInt(void);
extern void __osRestoreInt(u32);

/**
 * Inserts timer t into the sorted timer list __osTimerList (a circular list
 * with a sentinel head). Each entry's value is the delay after the previous
 * one, so t->value is made relative to the entries before it, and the next
 * timer's value is reduced by t's delay. Returns the relative delay stored
 * in t->value. Interrupts are masked around the list update.
 */
OSTime __osInsertTimer(OSTimer *timer) {
    OSTimer *nextTimer;
    OSTime delayRemaining;
    u32 savedMask = __osDisableInt();

    nextTimer = __osTimerList->next;
    delayRemaining = timer->value;
    for (; nextTimer != __osTimerList && delayRemaining > nextTimer->value; nextTimer = nextTimer->next) {
        delayRemaining -= nextTimer->value;
    }

    timer->value = delayRemaining;

    if (nextTimer != __osTimerList) {
        nextTimer->value -= delayRemaining;
    }

    timer->next = nextTimer;
    timer->prev = nextTimer->prev;
    nextTimer->prev->next = timer;
    nextTimer->prev = timer;
    __osRestoreInt(savedMask);
    return delayRemaining;
}
