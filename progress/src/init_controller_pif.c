typedef u64 OSTime;
typedef void *OSMesg;
typedef struct { void *a; void *b; s32 c; s32 d; s32 e; OSMesg *f; } OSMesgQueue;
typedef struct { u32 w[8]; } OSTimer;
typedef struct { u32 ramarray[15]; u32 pifstatus; } PifRam;
void osCreateMesgQueue(OSMesgQueue *, OSMesg *, s32);
s32 osSetTimer(OSTimer *, OSTime, OSTime, OSMesgQueue *, OSMesg);
s32 receive_message(OSMesgQueue *, OSMesg *, s32);
OSTime osGetTime(void);
s32 __osSiRawStartDma(s32, void *);
void build_pif_status_request(u8);
void parse_pif_status_responses(u8 *, void *);
void init_si_queue(void);
extern s32 gPifInitDone;
extern u8 gControllerCount;
extern PifRam gPifRam;
extern u8 gPifCommandType;
extern OSMesgQueue gPifMesgQueue;
extern OSMesg gPifMesg;

/**
 * One-time PIF/controller initialization, called by the controller service thread. If already done it
 * returns 0; otherwise it waits out the remainder of OSTime 0x165A0BC with a timer message, sends a
 * per-channel status request over SI DMA for four controllers, parses the replies into the
 * connected-controller bit pattern and status array, initializes the SI queue, and creates the PIF
 * message queue. Returns the result of the second (read) DMA.
 */
s32 init_controller_pif(OSMesgQueue *siMesgQueue, u8 *connectedPattern, void *controllerStatus) {
    OSMesg receivedMesg;
    s32 dmaResult;
    OSTime currentTime;
    OSTimer timer;
    OSMesgQueue timerMesgQueue;

    {
        s32 *initDoneFlag = &gPifInitDone;
        if (*initDoneFlag != 0) {
            return 0;
        }
        *initDoneFlag = 1;
    }
    currentTime = osGetTime();
    if (currentTime < 0x165A0BC) {
        osCreateMesgQueue(&timerMesgQueue, &receivedMesg, 1);
        osSetTimer(&timer, 0x165A0BC - currentTime, 0, &timerMesgQueue, &receivedMesg);
        receive_message(&timerMesgQueue, &receivedMesg, 1);
    }
    gControllerCount = 4;
    build_pif_status_request(0);
    dmaResult = __osSiRawStartDma(1, &gPifRam);
    receive_message(siMesgQueue, &receivedMesg, 1);
    dmaResult = __osSiRawStartDma(0, &gPifRam);
    receive_message(siMesgQueue, &receivedMesg, 1);
    parse_pif_status_responses(connectedPattern, controllerStatus);
    gPifCommandType = 0;
    init_si_queue();
    osCreateMesgQueue(&gPifMesgQueue, &gPifMesg, 1);
    return dmaResult;
}
