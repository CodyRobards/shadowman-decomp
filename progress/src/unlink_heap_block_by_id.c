typedef struct Node {
    struct Node *next;
    struct Node **prev;
    s32 id;
    u8 flags;
} Node;

typedef struct ListHead {
    s32 val;
    Node *head;
} ListHead;

extern ListHead gHeapBlockHead;
s32 mem_block_append(void *, s32);

/**
 * Removes the heap block with the given id from the allocated doubly-linked list
 * (gHeapBlockHead.head): if the block's flags have bit 4 set it is left in place, otherwise it is
 * unlinked, its prev/next are cleared, and it is appended to the free list headed by
 * gHeapBlockHead.val via mem_block_append. Returns 0 when the block was found either way, or -1 when no
 * block has that id. Called by mem_block_free, which coalesces the heap on success.
 */
s32 unlink_heap_block_by_id(s32 id) {
    ListHead *listHead = &gHeapBlockHead;
    Node *node = listHead->head;

    while (node != NULL) {
        if (node->id == id) {
            if (!(node->flags & 4)) {
                if (node->prev != NULL) {
                    *node->prev = node->next;
                }
                if (node->next != NULL) {
                    node->next->prev = node->prev;
                }
                node->prev = NULL;
                node->next = NULL;
                mem_block_append(node, gHeapBlockHead.val);
                return 0;
            }
            return 0;
        }
        node = node->next;
    }
    return -1;
}
