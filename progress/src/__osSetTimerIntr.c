/* identical to __osSetTimerIntr in PENNY RACERS (local match library) (matched), with its names changed by decompdecomp */
/* adapted from similar verified C in __osSetTimerIntr in V-RALLY-PAL (matched), with its names changed by decompdecomp */
typedef u64 OSTime;
typedef struct OSTimer_s OSTimer;
extern u32 __osDisableInt(void);
extern void __osRestoreInt(u32);
extern u32 osGetCount(void);
extern void __osSetCompare(u32);
extern u32 gOsTimerCompareBaseCount;

/* Schedules the next timer interrupt: the compare value is the current count plus tim.
 * Interrupts are masked while the compare register is written. */
/**
 * libultra: schedules the next timer interrupt by setting the compare register to the current count
 * plus tim, with interrupts masked during the write.
 */
void __osSetTimerIntr(OSTime tim)
{
    OSTime newCompare;
    u32 savedMask;

    savedMask = __osDisableInt();
    gOsTimerCompareBaseCount = osGetCount();
    newCompare = gOsTimerCompareBaseCount + tim;
    __osSetCompare(newCompare);
    __osRestoreInt(savedMask);
}

