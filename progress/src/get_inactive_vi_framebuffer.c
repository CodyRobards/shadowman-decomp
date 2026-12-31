/* adapted from similar verified C in func_80039B10 in PENNY RACERS (matched), with its names changed by decompdecomp */
/* identical to func_80039AD0 (matched), with its names changed by decompdecomp */
s32 __osDisableInt(void);
void __osRestoreInt(s32);
extern s32 *gCurrentViContextPtr;

/**
 * Returns the framebuffer word (+4) of the inactive VI context pointed to by gCurrentViContextPtr, read with
 * interrupts disabled via __osDisableInt/__osRestoreInt. Used by dequeue_next_sp_task, which compares
 * a queued SP task's +4 word against it.
 */
s32 get_inactive_vi_framebuffer(void) {
    s32 framebuffer;
    s32 savedIntrState;

    savedIntrState = __osDisableInt();
    framebuffer = gCurrentViContextPtr[1];
    __osRestoreInt(savedIntrState);
    return framebuffer;
}

