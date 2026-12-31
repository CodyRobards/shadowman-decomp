typedef struct N { struct N *next; struct N *prev; char *obj; char pad[8]; short idx; } N;
typedef struct E { char pad[0x18]; u16 flags; char pad2[0x2C-0x1A]; } E;
extern E gActorInfoTable[];
extern N **gObjectListHeads;

/**
 * Moves a node to a different object list: unless the node's object-template entry
 * (gActorInfoTable[node->idx]) has flag 0x40 set, it unlinks the node from its doubly-linked list and inserts
 * it right after gObjectListHeads[listIndex]; either way it records listIndex in the linked object at
 * +0x71.
 */
void move_node_to_object_list(N *node, s32 listIndex) {
    N *listHead;
    char *object = node->obj;
    if (!(gActorInfoTable[node->idx].flags & 0x40)) {
        listHead = gObjectListHeads[listIndex];
        node->prev->next = node->next;
        node->next->prev = node->prev;
        node->next = listHead->next;
        node->prev = listHead;
        listHead->next->prev = node;
        listHead->next = node;
    }
    object[0x71] = listIndex;
}

