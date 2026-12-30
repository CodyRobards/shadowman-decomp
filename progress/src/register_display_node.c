typedef struct DisplayNode {
    union { u32 word; struct { u16 flags, index; } parts; } header;
    u32 unused;
    struct DisplayNode *next;
} DisplayNode;
typedef struct DisplayEntry {
    u32 data[5];
    struct DisplayEntry *link;
} DisplayEntry;
extern DisplayNode *volatile gDisplayNodeListHead;
extern union { s32 value; struct { u16 high, low; } parts; } gDisplayEntryCount;
extern s32 D_80058E0C;
extern s32 D_80058E0C;
extern DisplayEntry gDisplayEntries[];

/**
 * Registers a display node in the list headed by gDisplayNodeListHead,
 * which build_node_display_list walks to build the frame's display list.
 * If the node is not in the list yet, it is pushed at the head, its header
 * index is stamped with the current gDisplayEntryCount (then bits 16-22
 * of the header word are cleared for the caller to fill in), counter
 * D_80058E0C is charged 7, and the current display entry's link is cleared.
 * If the node is already registered, the current display entry is linked
 * to the entry at the node's previous header index instead, and the
 * node's index is restamped with the current count. The goto loop that
 * walks the list is kept as written because the match requires it.
 */
void register_display_node(DisplayNode *node) {
    u16 entryIndex;
    DisplayNode *oldHead;
    DisplayEntry *table;
    DisplayEntry *slot;
    DisplayNode *current = gDisplayNodeListHead;
    if (current == NULL)
        goto insert;
loop:
    if (current != node) {
        current = current->next;
        if (current != NULL)
            goto loop;
    }
    if (current != NULL)
        goto found;
insert:
    oldHead = gDisplayNodeListHead;
    entryIndex = gDisplayEntryCount.parts.low;
    gDisplayNodeListHead = node;
    node->next = oldHead;
    node->header.parts.index = entryIndex;
    node->header.word &= 0xFF80FFFF;
    D_80058E0C += 7;
    gDisplayEntries[gDisplayEntryCount.value].link = NULL;
    return;
found:
    table = gDisplayEntries;
    slot = table + gDisplayEntryCount.value;
    {
        u16 newIndex;
        newIndex = gDisplayEntryCount.parts.low;
        slot->link = table + node->header.parts.index;
        node->header.parts.index = newIndex;
    }
}
