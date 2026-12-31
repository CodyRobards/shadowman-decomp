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

void *allocate_list_node();                              /* extern */
M2C_UNK free_list_node(void *);                      /* extern */

/**
 * Creates an empty doubly-linked list: allocates a head node and an end/sentinel node, links
 * head->next to the end node and end->prev back to the head (the other link of each is null), and
 * zeroes both nodes' remaining fields (+8, +0x10, the s16 at +0x14 and +0x18). Returns the head, or
 * null if either allocation fails (the first node is returned to the free list in that case).
 */
void *create_list_head(void) {
    void *head;
    void *endNode;

    head = allocate_list_node();
    if (head != NULL) {
        endNode = allocate_list_node();
        if (endNode != NULL) {
            M2C_FIELD(head, s32 *, 4) = 0;
            M2C_FIELD(head, void **, 0) = endNode;
            M2C_FIELD(endNode, void **, 4) = head;
            M2C_FIELD(endNode, s32 *, 0) = 0;
            M2C_FIELD(head, s16 *, 0x14) = 0;
            M2C_FIELD(head, s32 *, 8) = 0;
            M2C_FIELD(head, s32 *, 0x10) = 0;
            M2C_FIELD(head, s32 *, 0x18) = 0;
            M2C_FIELD(endNode, s16 *, 0x14) = 0;
            M2C_FIELD(endNode, s32 *, 8) = 0;
            M2C_FIELD(endNode, s32 *, 0x10) = 0;
            M2C_FIELD(endNode, s32 *, 0x18) = 0;
            return head;
        }
        free_list_node(head);
        /* Duplicate return node #4. Try simplifying control flow for better match */
        return NULL;
    }
    return NULL;
}

