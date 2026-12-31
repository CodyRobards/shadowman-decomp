typedef struct Node {
    struct Node *next;
    s32 key;
    void *slot;
} Node;

void func_80117FBC(Node **arg0, Node *arg1) {
    Node *curr;
    Node *prev;
    s32 key;

    curr = *arg0;
    key = arg1->key;
    if (curr->key >= key) {
        do {
            prev = curr;
            curr = curr->next;
        } while (curr->key >= key);
    }
    arg1->next = prev->next;
    prev->next = arg1;
    arg1->slot = arg0;
}
