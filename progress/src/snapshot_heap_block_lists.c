/* Snapshot taken of the two heap-block lists (gHeapBlockHead[0] and [1]):
 * how many blocks each list holds, the block pointers themselves (up to
 * the 16 stored here), how many 20-byte entries the copied table holds,
 * and that table's allocated copy. */
typedef struct {
    u16 list0Count;
    u16 list1Count;
    u16 entryCount;
    u16 pad;
    void **list0Blocks[16];
    void **list1Blocks[16];
    void *copiedTable;
} HeapBlockSnapshot;
extern HeapBlockSnapshot gHeapBlockSnapshot;
extern void **gHeapBlockHead[];
extern s32 D_100540;
extern s32 gBlockDescriptorTable;
void *alloc_zeroed_block(s32, s32, s32 *);
s32 count_list_nodes(void **);
void *memcpy(void *, const void *, unsigned long);

/**
 * Snapshots the heap-block lists at startup (called once from the main
 * loop's setup): records each list's block count, walks both lists
 * storing up to 16 block pointers per list, and copies the 100-entry
 * table that follows the snapshot struct into a fresh 0x7D0-byte
 * zeroed block.
 */
void snapshot_heap_block_lists(void) {
    void **node;
    s16 index;

    gHeapBlockSnapshot.entryCount = 0x64;
    gHeapBlockSnapshot.copiedTable = alloc_zeroed_block(0x7D0, 3, &D_100540);
    gHeapBlockSnapshot.list0Count = count_list_nodes(gHeapBlockHead[0]);
    gHeapBlockSnapshot.list1Count = count_list_nodes(gHeapBlockHead[1]);
    node = gHeapBlockHead[0];
    for (index = 0; index < gHeapBlockSnapshot.list0Count; index++) {
        gHeapBlockSnapshot.list0Blocks[index] = node;
        node = (void **)*node;
    }
    node = gHeapBlockHead[1];
    for (index = 0; index < gHeapBlockSnapshot.list1Count; index++) {
        gHeapBlockSnapshot.list1Blocks[index] = node;
        node = (void **)*node;
    }
    memcpy(gHeapBlockSnapshot.copiedTable, &gBlockDescriptorTable, gHeapBlockSnapshot.entryCount * 0x14);
}
