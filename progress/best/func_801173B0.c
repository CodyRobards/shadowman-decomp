typedef u64 OSTime;
typedef struct OSTimer_s OSTimer;
typedef struct OSMesgQueue_s OSMesgQueue;
typedef void *OSMesg;
struct OSTimer_s { OSTimer *next; OSTimer *prev; OSTime interval; OSTime value; OSMesgQueue *mq; OSMesg msg; };
extern OSTimer *__osTimerList;
extern u32 D_80050440;
extern s32 osGetCount(void);
extern void __osSetCompare(u32);
extern void __osSetTimerIntr(OSTime);
extern OSTime __osInsertTimer(OSTimer *);
extern s32 func_80116EB0(OSMesgQueue *, OSMesg, s32);
extern void func_80118550(u32);

void func_801173B0(void) {
    OSTimer *timer;
    OSTime elapsed;
    OSTime oldTime;

    if (__osTimerList->next == __osTimerList) return;
    for (;;) {
        do { do { do { timer = __osTimerList->next; } while (0); } while (0); } while (0);
        if (timer == __osTimerList) {
            __osSetCompare(0);
            (*(s32 *)&D_80050440) = 0;
            return;
        }
        elapsed = (u32)osGetCount() - (*(s32 *)&D_80050440);
        (*(s32 *)&D_80050440) = osGetCount();
        if (timer->value > elapsed) {
            timer->value -= elapsed;
            do { __osSetTimerIntr(timer->value); } while (0);
            return;
        }
        do { do { do { timer->prev->next = timer->next; } while (0); } while (0); } while (0);
        do { do { do { timer->next->prev = timer->prev; } while (0); } while (0); } while (0);
        do { do { do { timer->next = 0; } while (0); } while (0); } while (0);
        do { do { do { timer->prev = 0; } while (0); } while (0); } while (0);
        if (timer->mq != 0) func_80116EB0(timer->mq, timer->msg, 0);
        if (timer->interval != 0) {
            do { do { do { timer->value = timer->interval; } while (0); } while (0); } while (0);
            do { do { do { __osInsertTimer(timer); } while (0); } while (0); } while (0);
        }
    }
}
