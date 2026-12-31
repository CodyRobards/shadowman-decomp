typedef struct AMDMABuffer {
    struct AMDMABuffer *next;
    struct AMDMABuffer *prev;
    u32 startAddr;
    s32 lastFrame;
    u8 *ptr;
} AMDMABuffer;

typedef struct {
    u8 initialized;
    u8 pad01[3];
    AMDMABuffer *firstUsed;
    AMDMABuffer *firstFree;
} AMDMAState;

extern AMDMABuffer D_10B17C[];
extern AMDMAState gAmDmaState;
extern AMDMABuffer gAudioDmaBuffers[];

/**
 * One-time init of the audio DMA manager state, called through a table: on the
 * first call it marks the state initialized, seeds the free list with the
 * gAudioDmaBuffers pool and clears the used list. Every call stores the state
 * at *stateOut and returns D_10B17C, the 416-byte block preceding this function.
 */
AMDMABuffer *audio_node_list_init(AMDMAState **stateOut) {
    if (gAmDmaState.initialized == 0) {
        gAmDmaState.firstFree = gAudioDmaBuffers;
        gAmDmaState.firstUsed = 0;
        gAmDmaState.initialized = 1;
    }
    *stateOut = &gAmDmaState;
    return D_10B17C;
}
