#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
extern s32 D_8002D2B4;
extern void **D_8002E0A0;
extern s32 *D_80030C54;
extern void **D_80030C58;

typedef struct Node {
    struct Node *next;
    s32 pad4;
    void *info;
    s32 pad0C[3];
    s32 flags;
} Node;

void func_8023959C(void (*arg0)(void *, void *)) {
    Node *n;
    Node *next;
    void *info;
    s32 *s;

    n = *(Node **)((void **)D_80030C58)[D_8002D2B4];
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
        s = D_80030C54 + (D_8002D2B4 << 3);
        for (i = 0; s[i] != -1; i++) {
            n = *(Node **)((void **)D_80030C58)[s[i]];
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

    n = (Node *)*D_8002E0A0;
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

