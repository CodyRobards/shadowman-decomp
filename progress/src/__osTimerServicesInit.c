extern void *__osTimerList;
extern s32 gOsTimerLastCount;
extern s32 gViInterruptCount;
extern s64 gOsTimerBaseTime;
typedef struct { void *m0; void *m4; s64 m8; s64 m10; s32 m18; s32 m1C; } RecList;
void __osTimerServicesInit(void) {
    s64 zero = 0;
    RecList *list = (RecList *)__osTimerList;
    gOsTimerBaseTime = zero;
    gOsTimerLastCount = 0;
    gViInterruptCount = 0;
    list->m10 = zero;
    list->m8 = zero;
    list->m4 = (void *)list;
    list->m0 = (void *)list;
    list->m18 = 0;
    list->m1C = 0;
}
