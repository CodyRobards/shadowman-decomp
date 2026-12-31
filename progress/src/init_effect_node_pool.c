typedef struct Node802B7270 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[8];
    s8 unk14;
    s8 unk15;
    s8 unk16;
    s8 unk17;
    s8 unk18;
    s8 unk19;
    u8 pad1A[2];
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    struct Node802B7270 *next;
    u8 pad2C[4];
} Node802B7270;

Node802B7270 *mem_block_alloc_zeroed(s32, s32, s32);
void noop_effect_node_pool_init_hook(void);
extern Node802B7270 *gEffectNodeFreeList;
extern Node802B7270 *gEffectNodePoolBase;
extern s32 gEffectNodeList;

/**
 * Initializes the effect node pool: clears the active node list, allocates a 0x960-byte zeroed block
 * (50 nodes of 0x30 bytes) into the free-list head and pool base, links nodes 0-48 to their successors
 * (terminating node 49 with a null next) while zeroing their known fields, then calls the empty
 * noop_effect_node_pool_init_hook hook.
 */
void init_effect_node_pool(void) {
    u32 nodeIndex;

    gEffectNodeList = 0;
    gEffectNodeFreeList = gEffectNodePoolBase = mem_block_alloc_zeroed(0x960, 2, 0);
    for (nodeIndex = 0; nodeIndex < 0x31; nodeIndex++) {
        gEffectNodePoolBase[nodeIndex].next = &gEffectNodePoolBase[nodeIndex + 1];
        gEffectNodePoolBase[nodeIndex].unk0 = 0;
        gEffectNodePoolBase[nodeIndex].unk8 = 0;
        gEffectNodePoolBase[nodeIndex].unk14 = 0;
        gEffectNodePoolBase[nodeIndex].unk15 = 0;
        gEffectNodePoolBase[nodeIndex].unk1C = 0;
        gEffectNodePoolBase[nodeIndex].unk20 = 0;
        gEffectNodePoolBase[nodeIndex].unk24 = 0;
        gEffectNodePoolBase[nodeIndex].unk16 = 0;
        gEffectNodePoolBase[nodeIndex].unk17 = 0;
        gEffectNodePoolBase[nodeIndex].unk18 = 0;
        gEffectNodePoolBase[nodeIndex].unk19 = 0;
    }
    gEffectNodePoolBase[nodeIndex].next = 0;
    noop_effect_node_pool_init_hook();
}

