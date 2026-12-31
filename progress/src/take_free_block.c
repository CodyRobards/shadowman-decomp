/* Heap-block descriptor (20 bytes). Descriptors live in a pool linked
 * through poolNext (+0x10). When one is taken it is reused as a heap
 * block: usedNext/usedPrev (+0x00/+0x04) become the used-list links,
 * start (+0x08) holds the allocation address filled in by the caller,
 * and the word at +0x0C packs `state` (low byte) over `size` (24 bits).
 * Descriptor states: 0 = free in the pool, 1 = taken, 2 = first
 * descriptor of a chunk that has not been carved yet. */
typedef struct HeapBlockDescriptor {
    struct HeapBlockDescriptor *usedNext;
    struct HeapBlockDescriptor *usedPrev;
    u32 start;
    u32 state : 8;
    u32 size : 24;
    struct HeapBlockDescriptor *poolNext;
} HeapBlockDescriptor;
extern HeapBlockDescriptor *gBlockDescriptorPoolHead;
extern HeapBlockDescriptor *gCachedFreeDescriptor;
void *alloc_zeroed_block(s32, s32, s32);
s8 *set_mem(s8 *, s8, s32);

static inline HeapBlockDescriptor *take(HeapBlockDescriptor *descriptor) {
    if (descriptor->poolNext != NULL) {
        gCachedFreeDescriptor = descriptor->poolNext;
    }
    descriptor->usedNext = NULL;
    descriptor->usedPrev = NULL;
    descriptor->start = 0;
    descriptor->size = 0;
    descriptor->state = 1;
    return descriptor;
}

/**
 * Takes a free heap-block descriptor from the descriptor pool and
 * returns it (marked taken, used-list links cleared), or NULL if the
 * pool has no free descriptor and no chunk left to carve.
 *
 * The cached descriptor (gCachedFreeDescriptor) is tried first, then
 * the pool is scanned from gBlockDescriptorPoolHead. If nothing is
 * free, the first descriptor still marked 2 (the head of an uncarved
 * chunk) is freed and a fresh 2000-byte chunk of 100 descriptors is
 * allocated, zeroed, linked into the pool after its last descriptor,
 * and marked with state 2 on its first descriptor before retrying.
 */
HeapBlockDescriptor *take_free_block(void) {
    HeapBlockDescriptor *descriptor;
    HeapBlockDescriptor *lastDescriptor;
    HeapBlockDescriptor *newChunk;
    s16 i;

retry:
    if (gCachedFreeDescriptor->state == 0) {
        descriptor = gCachedFreeDescriptor;
        return take(descriptor);
    }
    for (lastDescriptor = descriptor = gBlockDescriptorPoolHead; descriptor != NULL; descriptor = descriptor->poolNext) {
        lastDescriptor = descriptor;
        if (descriptor->state == 0) {
            return take(descriptor);
        }
    }
    for (descriptor = gBlockDescriptorPoolHead; descriptor != NULL; descriptor = descriptor->poolNext) {
        if (descriptor->state == 2) {
            descriptor->state = 0;
            newChunk = (HeapBlockDescriptor *)alloc_zeroed_block(2000, 4, 0);
            set_mem((s8 *)newChunk, 0, 2000);
            for (i = 0; i < 100; i++) {
                if (i < 99) {
                    newChunk[i].poolNext = &newChunk[i + 1];
                }
                newChunk[i].state = 0;
            }
            newChunk->state = 2;
            lastDescriptor->poolNext = newChunk;
            goto retry;
        }
    }
    return NULL;
}
