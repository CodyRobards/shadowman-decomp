typedef struct AudLink {
    struct AudLink *next;
    struct AudLink *prev;
} AudLink;

typedef struct AudDmaBuf {
    AudLink node;
    u32 startAddr;
    u32 lastFrame;
    u8 *ptr;
} AudDmaBuf;

typedef struct {
    u8 initialized;
    AudDmaBuf *firstUsed;
    AudDmaBuf *firstFree;
} AudDmaState;

extern u32 gAudioFrameCounter;
extern u32 gAmDmaIoMsgIndex;
extern AudDmaState gAmDmaState;
extern u8 gAmDmaIoMsgQueue[];
void alUnlink(void *);
void alLink(void *, void *);
void receive_message(void *, s32 *, s32);

/**
 * Drains the pending audio DMA completion messages (gAmDmaIoMsgIndex of them,
 * into a dummy slot), then moves every used DMA buffer that was last touched
 * more than one frame ago (lastFrame + 1 < gAudioFrameCounter) from the used
 * list to the head of the free list. Resets the message index and advances
 * the audio frame counter.
 */
void retire_old_audio_dma_buffers(void) {
    s32 dummyMsg;
    u32 i;
    AudDmaBuf *buf;
    AudDmaBuf *next;

    dummyMsg = 0;
    for (i = 0; i < gAmDmaIoMsgIndex; i++) {
        receive_message(gAmDmaIoMsgQueue, &dummyMsg, 1);
    }
    buf = gAmDmaState.firstUsed;
    while (buf != NULL) {
        next = (AudDmaBuf *)buf->node.next;
        if (buf->lastFrame + 1 < gAudioFrameCounter) {
            if (gAmDmaState.firstUsed == buf) {
                gAmDmaState.firstUsed = next;
            }
            alUnlink(buf);
            if (gAmDmaState.firstFree != NULL) {
                alLink(buf, gAmDmaState.firstFree);
            } else {
                gAmDmaState.firstFree = buf;
                buf->node.next = NULL;
                buf->node.prev = NULL;
            }
        }
        buf = next;
    }
    gAmDmaIoMsgIndex = 0;
    gAudioFrameCounter++;
}
