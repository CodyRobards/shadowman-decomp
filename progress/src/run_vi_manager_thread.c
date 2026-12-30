typedef struct { u16 type; u8 pri; u8 status; void *retQueue; } IoHdr;
typedef struct { IoHdr hdr; s32 pad[4]; } IoMesg;
typedef struct { s32 active; void *thread; void *cmdQueue; void *evtQueue; void *acsQueue; void *dma; void *edma; } DevMgr;
typedef struct { u16 state; u16 retraceCount; void *framep; void *modep; u32 control; void *msgq; void *msg; } ViContext;
extern u16 gViRetraceCount;
extern u32 gOsTimerLastCount;
extern u32 gViInterruptCount;
extern u64 gOsTimerBaseTime;
ViContext *get_current_vi_context(void);
s32 receiveMessage(void *, void *, s32);
s32 sendMessage(void *, void *, s32);
void vi_swap_context(void);
u32 osGetCount(void);
void __osTimerInterrupt(void);

void run_vi_manager_thread(void *arg) {
    ViContext *vc;
    DevMgr *dm;
    IoMesg *mb;
    u32 count;
    s32 first;

    mb = 0;
    first = 0;
    vc = get_current_vi_context();
    gViRetraceCount = vc->retraceCount;
    if (gViRetraceCount == 0) {
        gViRetraceCount = 1;
    }
    dm = (DevMgr *) arg;
    while (1) {
        receiveMessage(dm->evtQueue, &mb, 1);
        switch (mb->hdr.type) {
        case 13:
            vi_swap_context();
            gViRetraceCount--;
            if (gViRetraceCount == 0) {
                vc = get_current_vi_context();
                if (vc->msgq != 0) {
                    sendMessage(vc->msgq, vc->msg, 0);
                }
                gViRetraceCount = vc->retraceCount;
            }
            gViInterruptCount++;
            if (first) {
                count = osGetCount();
                gOsTimerBaseTime = count;
                first = 0;
            }
            count = gOsTimerLastCount;
            gOsTimerLastCount = osGetCount();
            count = gOsTimerLastCount - count;
            gOsTimerBaseTime = gOsTimerBaseTime + count;
            break;
        case 14:
            __osTimerInterrupt();
            break;
        }
    }
}
