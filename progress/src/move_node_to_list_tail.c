typedef struct ListNode { struct ListNode *next; struct ListNode *prev; } ListNode;

/**
 * Unlinks node from its doubly-linked list (next at +0, prev at +4) and inserts it at the head
 * slot *listHeadSlot of the destination list, whose head-word address serves as the sentinel
 * predecessor. Callers pass the current head-slot pointers held for the actor retire/destroy
 * queues and the sound task lists.
 */
void move_node_to_list_tail(ListNode *node, ListNode **listHeadSlot) {
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->next = *listHeadSlot;
    node->prev = (ListNode *) listHeadSlot;
    (*listHeadSlot)->prev = node;
    *listHeadSlot = node;
}
