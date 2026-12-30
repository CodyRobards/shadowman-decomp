typedef struct { u16 type; u8 pri; u8 status; void *retQueue; } IoHdr;
typedef struct { IoHdr hdr; s32 pad[4]; } IoMesg;
typedef struct { s32 active; void *thread; void *cmdQueue; void *evtQueue; void *acsQueue; void *dma; void *edma; } DevMgr;
extern DevMgr gOsDeviceManager;
extern u8 gOsDeviceThread[];
extern u8 gOsDeviceThreadStack[0x1000];
extern u8 gOsDeviceQueue[];
extern u8 gOsDeviceQueueBuffer[];
extern IoMesg D_80050360;
extern IoMesg D_80050380;
extern u8 D_116010[];
s32 __osDisableInt(void);
void __osRestoreInt(s32);
void __osTimerServicesInit(void);
void func_80115D60(void);
void func_80116790(void *, s32, void *, void *, void *, s32);
s32 get_thread_priority(void *);
void set_os_event_message(s32, void *, void *);
void func_80117040(void *, s32);
void resume_thread(void *);
void osCreateMesgQueue(void *, void *, s32);

void init_os_device_manager(s32 pri) {
    u32 savedMask;
    s32 oldPri;
    s32 myPri;

    if (gOsDeviceManager.active == 0) {
        __osTimerServicesInit();
        osCreateMesgQueue(gOsDeviceQueue, gOsDeviceQueueBuffer, 5);
        D_80050360.hdr.type = 13;
        D_80050360.hdr.pri = 0;
        D_80050360.hdr.retQueue = 0;
        D_80050380.hdr.type = 14;
        D_80050380.hdr.pri = 0;
        D_80050380.hdr.retQueue = 0;
        set_os_event_message(7, gOsDeviceQueue, &D_80050360);
        set_os_event_message(3, gOsDeviceQueue, &D_80050380);
        oldPri = -1;
        myPri = get_thread_priority(0);
        if (myPri < pri) {
            oldPri = myPri;
            func_80117040(0, pri);
        }
        savedMask = __osDisableInt();
        gOsDeviceManager.active = 1;
        gOsDeviceManager.thread = gOsDeviceThread;
        gOsDeviceManager.cmdQueue = gOsDeviceQueue;
        gOsDeviceManager.evtQueue = gOsDeviceQueue;
        gOsDeviceManager.acsQueue = 0;
        gOsDeviceManager.dma = 0;
        gOsDeviceManager.edma = 0;
        func_80116790(gOsDeviceThread, 0, D_116010, &gOsDeviceManager, &gOsDeviceThreadStack[0x1000], pri);
        func_80115D60();
        resume_thread(gOsDeviceThread);
        __osRestoreInt(savedMask);
        if (oldPri != -1) {
            func_80117040(0, oldPri);
        }
    }
}
