/* One node (0x1C bytes) of the game's doubly-linked lists: next at +0x00
 * (also the free-list link while the node sits on the free list), prev at
 * +0x04, and payload words the list helpers use (e.g. a callback at +0x10
 * in call_linked_list_callbacks, a word at +0x18 that allocate_list_node
 * zeroes). Only the link fields are touched here. */
typedef struct PooledListNode PooledListNode;
struct PooledListNode {
    PooledListNode *next;
    PooledListNode *prev;
    u8 pad08[0x14];
};

/* Head of the free list of pooled list nodes (free_list_node pushes onto
 * it, this function pops from it); NULL when the pool is empty. */
extern PooledListNode *gFreeListHead;

/* mem_block_alloc_zeroed returns the block address as an s32 in this codebase. */
PooledListNode *take_or_alloc_list_node(void);
s32 mem_block_alloc_zeroed(s32 size, s32 alignmentShift, s32 unused);

/**
 * Returns a detached list node (next and prev both NULL) ready to be linked
 * into a list: pops one off the free list headed by gFreeListHead (the new
 * head becomes its next), or, when that list is empty, allocates a fresh
 * zeroed 0x1C-byte node (4-byte aligned). allocate_list_node wraps this and
 * also zeroes the word at +0x18.
 */
PooledListNode *take_or_alloc_list_node(void) {
    PooledListNode *node;

    node = gFreeListHead;
    if (node != NULL) {
        gFreeListHead = node->next;
    } else {
        node = (PooledListNode *)mem_block_alloc_zeroed(0x1C, 2, 0);
    }
    node->next = NULL;
    node->prev = NULL;
    return node;
}
