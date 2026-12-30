extern s32 gActiveModelId;
extern void **gDefaultListHead;
extern s32 *D_80030C54;
extern void **gObjectListHeads;

typedef struct Node {
    struct Node *next;
    s32 pad4;
    void *info;
    s32 pad0C[3];
    s32 flags;
} Node;

void for_each_flagged_object(void (*arg0)(void *, void *)) {
    Node *n;
    Node *next;
    void *info;
    s32 *s;

    n = *(Node **)((void **)gObjectListHeads)[gActiveModelId];
    while (n != NULL) {
        next = n->next;
        if (n->flags & 2) {
            info = n->info;
            if (info != NULL) {
                arg0(n, info);
            }
        }
        n = next;
    }

    {
        s32 i;
        s = D_80030C54 + (gActiveModelId << 3);
        for (i = 0; s[i] != -1; i++) {
            n = *(Node **)((void **)gObjectListHeads)[s[i]];
            while (n != NULL) {
                next = n->next;
                if (n->flags & 2) {
                    info = n->info;
                    if ((info != NULL) && (*(u16 *)((u8 *)info + 0x7E) & 0x21)) {
                        arg0(n, info);
                    }
                }
                n = next;
            }
        }
    }

    n = (Node *)*gDefaultListHead;
    while (n != NULL) {
        next = n->next;
        if (n->flags & 2) {
            info = n->info;
            if ((info != NULL) && (*(u16 *)((u8 *)info + 0x7E) & 0x21)) {
                arg0(n, info);
            }
        }
        n = next;
    }
}

