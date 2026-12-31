extern void build_pif_pad_read_request(void);
extern void init_si_queue_and_wait(void);
extern void release_pad_read_lock(void);
extern s32 __osSiRawStartDma(s32, void *);
extern void receive_message(s32, s32, s32);
extern s32 gPifRam;
extern u8 gPifCommandType;

/**
 * Starts a controller pad read over the PIF/SI DMA. gPifCommandType
 * records which PIF command was last issued (0 = the status request in
 * start_controller_status_dma, 1 = this pad read): if the previous
 * command was not a pad read, the pad-read request is rebuilt in
 * gPifRam, DMAed out (direction 1) and the completion message is waited
 * on (mesgQueue, non-blocking flags 0/1 as in the original). The read
 * DMA (direction 0) is then always started, gPifCommandType is set to
 * 1, the pad-read lock is released and the DMA start result returned.
 * Called by run_controller_pak_thread.
 */
s32 start_controller_pad_read_dma(s32 mesgQueue) {
    s32 dmaResult;
    u8 *pifCommandType;

    init_si_queue_and_wait();
    pifCommandType = &gPifCommandType;
    if (*pifCommandType != 1) {
        build_pif_pad_read_request();
        __osSiRawStartDma(1, &gPifRam);
        receive_message(mesgQueue, 0, 1);
    }
    dmaResult = __osSiRawStartDma(0, &gPifRam);
    *pifCommandType = 1;
    release_pad_read_lock();
    return dmaResult;
}
