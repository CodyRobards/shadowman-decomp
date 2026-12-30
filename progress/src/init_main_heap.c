typedef struct MainHeapBlock {
    struct MainHeapBlock *usedNext;
    struct MainHeapBlock *usedPrev;
    u32 start;
    u32 state : 8;
    u32 size : 24;
} MainHeapBlock;

typedef struct {
    MainHeapBlock *block;
    s32 unk_04;
} MainHeapHead;

void init_block_descriptor_pool(void);
void *take_free_block(void);
extern s32 D_110000;
extern u32 gRamSize;
extern MainHeapHead gHeapBlockHead;

/**
 * Initialises the main heap with a single block covering the usable RAM
 * above 0x110000: takes a heap-block descriptor, marks the block's start
 * at (u32)&D_110000 | 0x80000000, and sets its size to the RAM size
 * (capped at 0x600000) minus that start address.
 */
void init_main_heap(void) {
    MainHeapBlock *mainBlock;

    init_block_descriptor_pool();
    gHeapBlockHead.block = take_free_block();
    mainBlock = gHeapBlockHead.block;
    gHeapBlockHead.unk_04 = 0;
    mainBlock->start = (u32)&D_110000 | 0x80000000;
    mainBlock->size = 0;
    if (gRamSize > 0x5FFFFF) {
        mainBlock->size = 0x600000;
    } else {
        mainBlock->size = gRamSize;
    }
    mainBlock->size = mainBlock->size - mainBlock->start;
}
