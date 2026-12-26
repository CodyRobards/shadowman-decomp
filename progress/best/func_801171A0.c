typedef struct OSThread_s {
    struct OSThread_s *next;
    s32 priority;
    struct OSThread_s **queue;
    struct OSThread_s *tlnext;
    u16 state;
    u16 flags;
} OSThread;

extern u32 __osDisableInt(void);
extern void __osRestoreInt(u32);
extern void func_80117FB8(OSThread **, OSThread *);
extern OSThread *func_80118008(OSThread **);
extern void func_80118020(void);
extern void func_80117E1C(OSThread **);
extern OSThread *D_800285E0;
extern OSThread *D_800285D8;

void func_801171A0(OSThread *t) {
    OSThread **__base_D_800285E0;
    register u32 saveMask = __osDisableInt();

    do { do { switch (t->state) {
    case 8:
        t->state = 2;
        func_80117FB8(&D_800285D8, t);
        break;
    case 1:
        if (t->queue == NULL || t->queue == &D_800285D8) {
            t->state = 2;
            func_80117FB8(&D_800285D8, t);
        } else {
            t->state = 8;
            func_80117FB8(t->queue, t);
            func_80117FB8(&D_800285D8, func_80118008(t->queue));
        }
        break;
    } } while (0); } while (0);
    __base_D_800285E0 = &D_800285E0;
    if ((*__base_D_800285E0) == NULL) {
        /*__repair_pointer_balance*/if ((unsigned long)__base_D_800285E0 & 0x100) {
func_80118020();
} else {
func_80118020();
}
    } else if ((*__base_D_800285E0)->priority < D_800285D8->priority) {
        (*__base_D_800285E0)->state = 2;
        func_80117E1C(&D_800285D8);
    }
    __osRestoreInt(saveMask);
}
