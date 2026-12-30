typedef struct N { struct N *next; struct N *prev; char *owner; } N;
extern N **gTeamListHeads;

void move_node_to_team_list(N *a, s32 i) {
    N *p = a->prev;
    N *n = a->next;
    char *o = a->owner;
    N *h = gTeamListHeads[i];
    p->next = n;
    a->next->prev = a->prev;
    a->next = h->next;
    a->prev = h;
    h->next->prev = a;
    h->next = a;
    o[0x71] = i;
}

