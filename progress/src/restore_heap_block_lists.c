void init_block_descriptor_pool(void); u8 *memcpy(u8 *,u8 *,s32);
typedef struct Node { struct Node *next; } Node;
typedef struct { u16 n0, n1, n2, pad; Node *a[16]; Node *b[16]; u8 *data; } S_4A510;
extern S_4A510 gHeapBlockSnapshot; extern u8 gBlockDescriptorTable[]; extern Node gHeapBlockHead, gHeapBlockSecondHead;
/**
 * Restores the heap block lists from the startup snapshot (inverse of snapshot_heap_block_lists):
 * reinitializes the 100-entry block descriptor pool, copies the saved descriptor table back into
 * gBlockDescriptorTable, then relinks the first list (from gHeapBlockHead) from the snapshot's first
 * block pointers and the second list (from gHeapBlockSecondHead, the second head) from its pointers. Called when
 * resetting state / switching views.
 */
void restore_heap_block_lists(void) {
    s16 index; Node *node;
    init_block_descriptor_pool();
    memcpy(gBlockDescriptorTable, gHeapBlockSnapshot.data, gHeapBlockSnapshot.n2 * 0x14);
    node = &gHeapBlockHead;
    for (index = 0; index < gHeapBlockSnapshot.n0; index++) { node->next = gHeapBlockSnapshot.a[index]; node = node->next; }
    node = &gHeapBlockSecondHead;
    for (index = 0; index < gHeapBlockSnapshot.n1; index++) { node->next = gHeapBlockSnapshot.b[index]; node = node->next; }
}
