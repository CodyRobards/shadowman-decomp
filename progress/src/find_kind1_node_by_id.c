typedef struct Node { struct Node *next; char pad[0x10]; s16 id; s16 pad2; s32 kind; } Node;
extern Node **gTeamListHeads;
extern s32 gHighestModelEntryIndex;

/**
 * Searches every team list (0..gHighestModelEntryIndex) for a node with kind 1 and the given id,
 * returning the first match or NULL. Used by reset_level_entry_flags to find the id-0x1F node it moves
 * to team list 0x10 on levels 3 and 0x13.
 */
Node *find_kind1_node_by_id(s16 id) {
    s32 listIndex;
    Node *node;
    for (listIndex = 0; listIndex <= gHighestModelEntryIndex; listIndex++) {
        for (node = gTeamListHeads[listIndex]; node != NULL; node = node->next) {
            if (node->kind == 1 && node->id == id) return node;
        }
    }
    return NULL;
}

