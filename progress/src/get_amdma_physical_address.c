typedef struct AMDMABuffer {
    struct AMDMABuffer *next;
    struct AMDMABuffer *prev;
    u32 startAddr;
    s32 lastFrame;
    u8 *ptr;
} AMDMABuffer;

typedef struct {
    u8 initialized;
    AMDMABuffer *firstUsed;
    AMDMABuffer *firstFree;
} AMDMAState;

typedef struct { u8 pad[0x14]; } AMIOMsg;

extern void alLink(void *, void *);
extern void alUnlink(void *);
extern s32 post_dma_transfer(void *, s32, s32, u32, void *, s32, void *);
extern s32 get_dram_physical_address(void *);
extern s32 gAudioFrameCounter;
extern s32 gAmDmaIoMsgIndex;
extern s32 gAudioDmaBase;
extern AMDMAState gAmDmaState;
extern u8 gAmDmaIoMsgQueue[];
extern AMIOMsg gAmDmaIoMsgs[];

/**
 * Audio DMA manager lookup: returns the physical DRAM address for the [address, address+length) range.
 * If an already-DMAed 0x300-byte AMDMABuffer covers the range it is reused and stamped with the
 * current frame; otherwise a free buffer is taken from the free list, linked into the used list in
 * address order, DMAed in, and its physical address (plus the odd-byte offset dropped for the
 * transfer) is returned. K2SEG addresses are passed straight to get_dram_physical_address.
 */
s32 get_amdma_physical_address(s32 address, s32 length) {
    u8 *bufferPtr;
    s32 oddByte;
    s32 endAddress;
    s32 bufferEnd;
    AMDMABuffer *buffer;
    AMDMABuffer *prevBuffer;

    prevBuffer = 0;
    address += gAudioDmaBase;
    buffer = gAmDmaState.firstUsed;
    endAddress = address + length;

    if ((address & 0xF0000000) == 0x80000000) {
        return get_dram_physical_address((void *)address);
    }

    while (buffer) {
        bufferEnd = buffer->startAddr + 0x300;
        if (buffer->startAddr > address) {
            break;
        } else if (endAddress <= bufferEnd) {
            buffer->lastFrame = gAudioFrameCounter;
            bufferPtr = buffer->ptr + address - buffer->startAddr;
            return get_dram_physical_address(bufferPtr);
        }
        prevBuffer = buffer;
        buffer = buffer->next;
    }

    buffer = gAmDmaState.firstFree;
    gAmDmaState.firstFree = buffer->next;
    alUnlink(buffer);

    if (prevBuffer) {
        alLink(buffer, prevBuffer);
    } else if (gAmDmaState.firstUsed) {
        prevBuffer = gAmDmaState.firstUsed;
        gAmDmaState.firstUsed = buffer;
        buffer->next = prevBuffer;
        buffer->prev = 0;
        prevBuffer->prev = buffer;
    } else {
        gAmDmaState.firstUsed = buffer;
        buffer->next = 0;
        buffer->prev = 0;
    }

    bufferPtr = buffer->ptr;
    oddByte = address & 0x1;
    address -= oddByte;
    buffer->startAddr = address;
    buffer->lastFrame = gAudioFrameCounter;

    post_dma_transfer(&gAmDmaIoMsgs[gAmDmaIoMsgIndex++], 1, 0, address, bufferPtr, 0x300, gAmDmaIoMsgQueue);

    return get_dram_physical_address(bufferPtr) + oddByte;
}

