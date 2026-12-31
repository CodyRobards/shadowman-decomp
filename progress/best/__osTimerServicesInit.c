/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
extern void *__osTimerList;
extern s32 gOsTimerLastCount;
extern s32 gViInterruptCount;

typedef struct {
    s32 m0;
    s32 m4;
} Rec___osTimerServicesInit_gOsTimerBaseTime;
extern Rec___osTimerServicesInit_gOsTimerBaseTime gOsTimerBaseTime;
typedef struct {
    void *m0;
    void *m4;
    s32 m8;
    s32 mC;
    s32 m10;
    s32 m14;
    s32 m18;
    s32 m1C;
} Rec___osTimerServicesInit___osTimerList;

void __osTimerServicesInit(void) {
    gOsTimerBaseTime.m0 = 0;
    gOsTimerBaseTime.m4 = 0;
    gOsTimerLastCount = 0;
    gViInterruptCount = 0;
    (((Rec___osTimerServicesInit___osTimerList *) __osTimerList)->m10) = 0;
    (((Rec___osTimerServicesInit___osTimerList *) __osTimerList)->m14) = 0;
    (((Rec___osTimerServicesInit___osTimerList *) __osTimerList)->m8) = 0;
    (((Rec___osTimerServicesInit___osTimerList *) __osTimerList)->mC) = 0;
    (((Rec___osTimerServicesInit___osTimerList *) __osTimerList)->m4) = (void *) __osTimerList;
    (((Rec___osTimerServicesInit___osTimerList *) __osTimerList)->m0) = (void *) __osTimerList;
    (((Rec___osTimerServicesInit___osTimerList *) __osTimerList)->m18) = 0;
    (((Rec___osTimerServicesInit___osTimerList *) __osTimerList)->m1C) = 0;
}
