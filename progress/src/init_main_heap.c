typedef struct {
    s32 unk_00;
    s32 unk_04;
    u32 start;
    u32 flags : 8;
    u32 size : 24;
} Block801034E0;

typedef struct {
    Block801034E0 *block;
    s32 unk_04;
} Heap801034E0;

void init_block_descriptor_pool(void);
void *take_free_block(void);
extern s32 D_110000;
extern u32 gRamSize;
extern Heap801034E0 gHeapBlockHead;

void init_main_heap(void) {
    Block801034E0 *p;

    init_block_descriptor_pool();
    gHeapBlockHead.block = take_free_block();
    p = gHeapBlockHead.block;
    gHeapBlockHead.unk_04 = 0;
    p->start = (u32)&D_110000 | 0x80000000;
    p->size = 0;
    if (gRamSize > 0x5FFFFF) {
        p->size = 0x600000;
    } else {
        p->size = gRamSize;
    }
    p->size = p->size - p->start;
}
