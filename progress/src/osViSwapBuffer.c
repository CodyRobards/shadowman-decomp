s32 __osDisableInt(void);
void __osRestoreInt(s32 interruptState);
extern ShadowmanOsViContext *gOsViContext;

/**
 * Swap the displayed framebuffer: with interrupts masked, point the
 * VI context at newFramebuffer and set bit 0x10 in its control word
 * (flagging the swap for the VI interrupt handler), then restore
 * interrupt state. Called by set_video_mode/complete_sp_task each
 * time the next framebuffer is presented.
 */
void osViSwapBuffer(void *newFramebuffer) {
    s32 savedInterrupts;

    savedInterrupts = __osDisableInt();
    gOsViContext->frameBuffer = newFramebuffer;
    gOsViContext->control |= 0x10;
    __osRestoreInt(savedInterrupts);
}
