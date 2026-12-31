typedef struct Node { struct Node *next; char pad[0x10]; s16 id; s16 pad2; s32 kind; } Node;
extern Node **gTeamListHeads;
extern s32 gHighestModelEntryIndex;

Node *find_kind1_node_by_id(s16 id) {
    s32 i;
    Node *n;
    for (i = 0; i <= gHighestModelEntryIndex; i++) {
        for (n = gTeamListHeads[i]; n != NULL; n = n->next) {
            if (n->kind == 1 && n->id == id) return n;
        }
    }
    return NULL;
}

