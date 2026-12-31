typedef struct { u16 type; u8 pri; u8 status; void *retQueue; } IoHdr;
typedef struct { IoHdr hdr; s32 pad[4]; } IoMesg;
typedef struct { s32 active; void *thread; void *cmdQueue; void *evtQueue; void *acsQueue; void *dma; void *edma; } DevMgr;
typedef struct { u16 state; u16 retraceCount; void *framep; void *modep; u32 control; void *msgq; void *msg; } ViContext;
extern u16 gViRetraceCount;
extern u32 gOsTimerLastCount;
extern u32 gViInterruptCount;
extern u64 gOsTimerBaseTime;
ViContext *get_current_vi_context(void);
s32 receive_message(void *, void *, s32);
s32 send_message(void *, void *, s32);
void vi_swap_context(void);
u32 osGetCount(void);
void __osTimerInterrupt(void);

/**
 * libultra-style VI manager thread (viMgrMain). It waits on the device manager's event queue: retrace
 * events (type 13) program the next VI context, count down gViRetraceCount and re-send the frame
 * message when it reaches zero, and fold the elapsed osGetCount delta into the osGetTime base; timer
 * events (type 14) run the OS timer interrupt handler. Never returns.
 */
void run_vi_manager_thread(void *arg) {
    ViContext *viContext;
    DevMgr *devMgr;
    IoMesg *evtMsg;
    u32 count;
    s32 first;

    evtMsg = 0;
    first = 0;
    viContext = get_current_vi_context();
    gViRetraceCount = viContext->retraceCount;
    if (gViRetraceCount == 0) {
        gViRetraceCount = 1;
    }
    devMgr = (DevMgr *) arg;
    while (1) {
        receive_message(devMgr->evtQueue, &evtMsg, 1);
        switch (evtMsg->hdr.type) {
        case 13:
            vi_swap_context();
            gViRetraceCount--;
            if (gViRetraceCount == 0) {
                viContext = get_current_vi_context();
                if (viContext->msgq != 0) {
                    send_message(viContext->msgq, viContext->msg, 0);
                }
                gViRetraceCount = viContext->retraceCount;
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
