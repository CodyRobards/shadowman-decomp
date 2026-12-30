s32 func_80105D98(void *);
s32 func_80115C90(s32);

typedef struct Node80105E18 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    struct Node80105E18 *next;
    s32 flags;
} Node80105E18;

typedef struct {
    Node80105E18 *cur;
    s32 unk4;
    s32 unk8;
    Node80105E18 *head;
} Queue80105E18;

extern Queue80105E18 gSpTaskState;
extern Node80105E18 *gQueuedSpTaskHead;

void func_80105E18(void) {
    Node80105E18 *node;

    node = gSpTaskState.cur;
    gSpTaskState.cur = 0;
    if ((node->flags & 4) && func_80115C90(node->unk0) != 0) {
        node->flags = (node->flags & ~4) | 8;
        if (gSpTaskState.head != 0) {
            node->next = gSpTaskState.head;
        } else {
            node->next = 0;
        }
        gQueuedSpTaskHead = node;
    } else {
        node->flags &= ~1;
        func_80105D98(node);
    }
}

