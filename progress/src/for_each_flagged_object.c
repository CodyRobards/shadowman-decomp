extern s32 gActiveModelId;
extern void **gDefaultListHead;
extern s32 *gExtraObjectListIds;
extern void **gObjectListHeads;

typedef struct Node {
    struct Node *next;
    s32 pad4;
    void *info;
    s32 pad0C[3];
    s32 flags;
} Node;

/**
 * Call callback(node, node->info) for every flagged object node
 * (flags & 2, with non-NULL info) in three groups of object lists: the
 * active model's list, the extra lists named for the active model in
 * gExtraObjectListIds (-1 terminated), and the default list. In the extra
 * and default lists the object's info must also have bit 0x01 or 0x20 set
 * in the u16 at info+0x7E. The next pointer is saved before the callback
 * so callbacks may modify the lists.
 */
void for_each_flagged_object(void (*callback)(void *, void *)) {
    Node *node;
    Node *nextNode;
    void *info;
    s32 *extraListIds;

    node = *(Node **)((void **)gObjectListHeads)[gActiveModelId];
    while (node != NULL) {
        nextNode = node->next;
        if (node->flags & 2) {
            info = node->info;
            if (info != NULL) {
                callback(node, info);
            }
        }
        node = nextNode;
    }

    {
        s32 listIndex;
        extraListIds = gExtraObjectListIds + (gActiveModelId << 3);
        for (listIndex = 0; extraListIds[listIndex] != -1; listIndex++) {
            node = *(Node **)((void **)gObjectListHeads)[extraListIds[listIndex]];
            while (node != NULL) {
                nextNode = node->next;
                if (node->flags & 2) {
                    info = node->info;
                    if ((info != NULL) && (*(u16 *)((u8 *)info + 0x7E) & 0x21)) {
                        callback(node, info);
                    }
                }
                node = nextNode;
            }
        }
    }

    node = (Node *)*gDefaultListHead;
    while (node != NULL) {
        nextNode = node->next;
        if (node->flags & 2) {
            info = node->info;
            if ((info != NULL) && (*(u16 *)((u8 *)info + 0x7E) & 0x21)) {
                callback(node, info);
            }
        }
        node = nextNode;
    }
}
