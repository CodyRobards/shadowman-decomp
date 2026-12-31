/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK build_pif_status_request(M2C_UNK);                     /* extern */
M2C_UNK init_si_queue_and_wait();                            /* extern */
M2C_UNK release_pad_read_lock();                            /* extern */
s32 __osSiRawStartDma(M2C_UNK, M2C_UNK *);              /* extern */
M2C_UNK receive_message(s32, M2C_UNK, M2C_UNK);       /* extern */
extern M2C_UNK gPifRam;
extern u8 gPifCommandType;

/**
 * Starts a controller-status PIF transaction for run_controller_pak_thread's command 2: waits for the
 * SI queue, and if the command-type byte at gPifCommandType is nonzero first builds the status request
 * in gPifRam, DMAs it (direction 1) and waits for completion on messageQueue. It then DMAs gPifRam in
 * direction 0, clears gPifCommandType, releases the pad-read lock and returns the direction-0 DMA
 * call's result.
 */
s32 start_controller_status_dma(s32 messageQueue) {
    u8 *commandTypeFlag;
    s32 unusedResult;

    init_si_queue_and_wait();
    commandTypeFlag = &gPifCommandType;
    if ((*commandTypeFlag) != 0) {
        build_pif_status_request(0);
        __osSiRawStartDma(1, &gPifRam);
        receive_message(messageQueue, 0, 1);
    }
    messageQueue = __osSiRawStartDma(0, &gPifRam);
    (*commandTypeFlag) = 0;
    release_pad_read_lock();
    return messageQueue;
}
