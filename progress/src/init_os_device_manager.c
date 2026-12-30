typedef struct { u16 type; u8 pri; u8 status; void *retQueue; } IoHdr;
typedef struct { IoHdr hdr; s32 pad[4]; } IoMesg;
typedef struct { s32 active; void *thread; void *cmdQueue; void *evtQueue; void *acsQueue; void *dma; void *edma; } DevMgr;
extern DevMgr gOsDeviceManager;
extern u8 gOsDeviceThread[];
extern u8 gOsDeviceThreadStack[0x1000];
extern u8 gOsDeviceQueue[];
extern u8 gOsDeviceQueueBuffer[];
extern IoMesg gOsDeviceEventMesgType13;
extern IoMesg gOsDeviceEventMesgType14;
/* Entry point of the device thread created below. */
extern u8 D_116010[];
s32 __osDisableInt(void);
void __osRestoreInt(s32);
void __osTimerServicesInit(void);
void init_vi_display_registers(void);
void init_thread_control_block(void *, s32, void *, void *, void *, s32);
s32 get_thread_priority(void *);
void set_os_event_message(s32, void *, void *);
void set_thread_priority(void *, s32);
void resume_thread(void *);
void osCreateMesgQueue(void *, void *, s32);

/* One-time OS device-manager bring-up, run only while gOsDeviceManager is
 * still inactive: start timer services, create the device message queue
 * (5 slots) and register the type-13/type-14 event messages for events 7
 * and 3, temporarily raise the current thread to the device thread's
 * priority while the thread control block is built, then start the device
 * thread at threadPriority with its stack, VI display registers set up,
 * and restore the caller's priority and interrupt mask. */
void init_os_device_manager(s32 threadPriority) {
    u32 savedInterruptMask;
    s32 savedPriority;
    s32 currentPriority;

    if (gOsDeviceManager.active == 0) {
        __osTimerServicesInit();
        osCreateMesgQueue(gOsDeviceQueue, gOsDeviceQueueBuffer, 5);
        gOsDeviceEventMesgType13.hdr.type = 13;
        gOsDeviceEventMesgType13.hdr.pri = 0;
        gOsDeviceEventMesgType13.hdr.retQueue = 0;
        gOsDeviceEventMesgType14.hdr.type = 14;
        gOsDeviceEventMesgType14.hdr.pri = 0;
        gOsDeviceEventMesgType14.hdr.retQueue = 0;
        set_os_event_message(7, gOsDeviceQueue, &gOsDeviceEventMesgType13);
        set_os_event_message(3, gOsDeviceQueue, &gOsDeviceEventMesgType14);
        savedPriority = -1;
        currentPriority = get_thread_priority(0);
        if (currentPriority < threadPriority) {
            savedPriority = currentPriority;
            set_thread_priority(0, threadPriority);
        }
        savedInterruptMask = __osDisableInt();
        gOsDeviceManager.active = 1;
        gOsDeviceManager.thread = gOsDeviceThread;
        gOsDeviceManager.cmdQueue = gOsDeviceQueue;
        gOsDeviceManager.evtQueue = gOsDeviceQueue;
        gOsDeviceManager.acsQueue = 0;
        gOsDeviceManager.dma = 0;
        gOsDeviceManager.edma = 0;
        init_thread_control_block(gOsDeviceThread, 0, D_116010, &gOsDeviceManager, &gOsDeviceThreadStack[0x1000], threadPriority);
        init_vi_display_registers();
        resume_thread(gOsDeviceThread);
        __osRestoreInt(savedInterruptMask);
        if (savedPriority != -1) {
            set_thread_priority(0, savedPriority);
        }
    }
}
