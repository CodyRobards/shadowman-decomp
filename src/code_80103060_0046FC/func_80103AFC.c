#include "common.h"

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

extern ListHead D_8004AD78;
s32 memBlockAppend(void *, s32);

s32 func_80103AFC(s32 id) {
    ListHead *h = &D_8004AD78;
    Node *n = h->head;

    while (n != NULL) {
        if (n->id == id) {
            if (!(n->flags & 4)) {
                if (n->prev != NULL) {
                    *n->prev = n->next;
                }
                if (n->next != NULL) {
                    n->next->prev = n->prev;
                }
                n->prev = NULL;
                n->next = NULL;
                memBlockAppend(n, D_8004AD78.val);
                return 0;
            }
            return 0;
        }
        n = n->next;
    }
    return -1;
}
