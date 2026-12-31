void sendMessage(void *, void *, s32);
extern u8 gBackgroundTaskPending;
extern u8 gBackgroundTaskSlot;
extern s8 gBackgroundTaskQueue;
extern s8 gBackgroundTaskMessages;

void post_background_task(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s8 *__base_D_80059118;
    s8 *p;
    s8 *base;

    base = &gBackgroundTaskQueue;
    if (*(s32 *)(base + 8) < *(s32 *)(base + 0x10)) {
        gBackgroundTaskPending = 1;
        do { __base_D_80059118 = &gBackgroundTaskMessages;
 p = __base_D_80059118 + (gBackgroundTaskSlot << 4);
        *(s32 *)(p + 8) = arg2;
        *(s32 *)(p + 0) = arg0;
        *(s32 *)(p + 4) = arg1;
        *(s32 *)(p + 0xC) = arg3;
        sendMessage(base, p, 0); } while (0);
        gBackgroundTaskSlot = (gBackgroundTaskSlot + 1) & 7;
    }
}

