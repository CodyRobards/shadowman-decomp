/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

extern M2C_UNK gTlbPageManager;

/**
 * Walks all 144 TLB page nodes in gTlbPageManager (16 bytes apart
 * starting at manager+0x928, counter word at node+0xC), incrementing
 * each counter and tracking the pre-increment min/max. Stores the
 * max at manager+0x1C, the min at +0x20, and the counter of the
 * node at the head of the free list (+0x1378, already incremented
 * by the walk) at +0x24.
 */
void update_tlb_page_node_counter_stats(void) {
    M2C_UNK *node;
    s32 i;
    u32 counter;
    u32 maxCounter;
    u32 minCounter;

    maxCounter = 0;
    minCounter = 0x80000000;
    i = 0;
    node = &gTlbPageManager;
    __repair_rows: {
        counter = M2C_FIELD(node, u32 *, 0x934);
        if (maxCounter < counter) {
            maxCounter = counter;
        }
        if (counter < minCounter) {
            minCounter = counter;
        }
        M2C_FIELD(node, u32 *, 0x934) = (u32) (counter + 1);
        i += 1;
        node = (M2C_UNK *)((s8 *)node + 0x10);
    }
if (i < 0x90) goto __repair_rows;
    { M2C_UNK *manager = &gTlbPageManager;
    M2C_FIELD(manager, u32 *, 0x1C) = maxCounter;
    M2C_FIELD(manager, u32 *, 0x20) = minCounter; }
    { M2C_UNK *manager = &gTlbPageManager; void *headNode = M2C_FIELD(manager, void **, 0x1378); M2C_FIELD(manager, s32 *, 0x24) = (s32) M2C_FIELD(headNode, s32 *, 0xC); }
}
