typedef struct Node { struct Node *next; char pad[0x10]; s16 id; s16 pad2; s32 key; } Node;
/**
 * Walks the singly-linked object list and returns the first node matching the wanted key and id, or
 * NULL if none matches.
 */
Node *find_list_node_by_key_and_id(Node **head, s32 wantKey, s16 wantId) {
    Node *cur = *head;
    Node *next;
    while (cur != NULL) {
        next = cur->next;
        if (cur->key == wantKey && cur->id == wantId) return cur;
        cur = next;
    }
    return NULL;
}

