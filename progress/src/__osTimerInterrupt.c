typedef u64 OSTime;
typedef struct OSTimer_s OSTimer;
typedef struct OSMesgQueue_s OSMesgQueue;
typedef void *OSMesg;
struct OSTimer_s { OSTimer *next; OSTimer *prev; OSTime interval; OSTime value; OSMesgQueue *mq; OSMesg msg; };
extern OSTimer *__osTimerList;
extern u32 gOsTimerCompareBaseCount;
extern u32 osGetCount(void);
extern void __osSetCompare(u32);
extern void __osSetTimerIntr(OSTime);
extern OSTime __osInsertTimer(OSTimer *);
extern s32 send_message(OSMesgQueue *, OSMesg, s32);

/**
 * libultra timer interrupt service: walks the due OSTimers, charging each the ticks elapsed since the
 * compare register was last programmed; timers whose value runs out are unlinked, their message is
 * posted to their queue, and periodic timers are re-armed and reinserted. Programs the compare
 * register for the next surviving timer, or clears it when the list empties.
 */
void __osTimerInterrupt(void) {
    OSTimer *timer;
    u32 now;
    u32 elapsedTicks;
    u32 *compareBaseCount;

    if (__osTimerList->next == __osTimerList) return;
    compareBaseCount = &gOsTimerCompareBaseCount;
loop:
    timer = __osTimerList->next;
    if (timer == __osTimerList) {
        __osSetCompare(0);
        gOsTimerCompareBaseCount = 0;
        return;
    }
    now = osGetCount();
    elapsedTicks = now - *compareBaseCount;
    *compareBaseCount = now;
    if (elapsedTicks < timer->value) {
        timer->value -= elapsedTicks;
        __osSetTimerIntr(timer->value);
        return;
    }
    timer->prev->next = timer->next;
    timer->next->prev = timer->prev;
    timer->next = 0;
    timer->prev = 0;
    if (timer->mq != 0) send_message(timer->mq, timer->msg, 0);
    if (timer->interval != 0) {
        timer->value = timer->interval;
        __osInsertTimer(timer);
    }
    goto loop;
}

