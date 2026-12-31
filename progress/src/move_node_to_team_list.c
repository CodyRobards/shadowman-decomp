typedef struct N { struct N *next; struct N *prev; char *owner; } N;
extern N **gTeamListHeads;

/**
 * Unlinks node from its current doubly-linked list (prev->next = next, node->next->prev = prev) and
 * inserts it right after the head sentinel of team list teamIndex (gTeamListHeads[teamIndex]): node
 * takes head->next, and both neighbours are repointed. Finally records the team index as a byte at
 * ownerBody+0x71.
 */
void move_node_to_team_list(N *node, s32 teamIndex) {
    N *prevNode = node->prev;
    N *nextNode = node->next;
    char *ownerBody = node->owner;
    N *teamHead = gTeamListHeads[teamIndex];
    prevNode->next = nextNode;
    node->next->prev = node->prev;
    node->next = teamHead->next;
    node->prev = teamHead;
    teamHead->next->prev = node;
    teamHead->next = node;
    ownerBody[0x71] = teamIndex;
}

