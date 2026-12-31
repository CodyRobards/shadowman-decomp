/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

/**
 * Insert a node at the head of a doubly-linked list: the node becomes
 * the new head (and the tail too when the list was empty), taking the
 * old head as its next. The mirror of link_list_node, which appends
 * at the tail; handle_tlb_page_load_complete uses this for a mapped
 * TLB page node whose frame-table entry was already present.
 */
void prepend_list_node(DoublyLinkedList *list, DoublyLinkedListNode *node) {
    DoublyLinkedListNode *oldHead;

    node->prev = NULL;
    node->next = list->head;
    oldHead = list->head;
    if (oldHead != NULL) {
        oldHead->prev = node;
    }
    list->head = node;
    if (list->tail == NULL) {
        list->tail = node;
    }
}
