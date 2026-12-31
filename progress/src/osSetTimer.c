typedef struct OSTimer {
    struct OSTimer *next;
    struct OSTimer *prev;
    u64 interval;
    u64 value;
    void *mq;
    void *msg;
} OSTimer;

u64 __osInsertTimer(OSTimer *);
void __osSetTimerIntr(u64);
extern OSTimer *__osTimerList;

/**
 * Arms an OS timer. Sets the timer's first expiry to countdown (or to
 * interval when countdown is zero, for a repeating timer), links it
 * unlinked, records the message queue and message to deliver on expiry,
 * then inserts it into the sorted timer list (__osInsertTimer). If the
 * timer became the head of the list, reprograms the timer interrupt
 * for the head's delay. Always returns 0.
 */
s32 osSetTimer(OSTimer *timer, u64 countdown, u64 interval, void *mq, void *msg) {
    u64 headDelay;

    timer->value = countdown;
    timer->next = NULL;
    timer->prev = NULL;
    timer->interval = interval;
    if (countdown == 0) {
        timer->value = interval;
    }
    timer->mq = mq;
    timer->msg = msg;
    headDelay = __osInsertTimer(timer);
    if (__osTimerList->next == timer) {
        __osSetTimerIntr(headDelay);
    }
    return 0;
}
