typedef struct Node { struct Node *next; u16 key; u16 cnt; u32 pad[2]; u8 *list; } Node;
extern Node gPageNodeListHead;
extern char gTlbPageNodes[];
extern s32 release_tlb_slot_page();
extern s32 send_message();

/**
 * TLB page-manager message type 2 handler: finds the page group matching message[1]>>12, unlinks it,
 * releases each used TLB slot page in its slot list, and sends the freed group node back on the reply
 * queue in message[2].
 */
void release_tlb_page_group(s32 *arg0) {
    Node *n;
    Node *prev;
    u8 *p;
    s32 i;
    char *a;
    u32 key = (u32)arg0[1] >> 12;

    n = &gPageNodeListHead;
    prev = 0;
    while (n != 0) {
        if (n->key == key) break;
        prev = n;
        n = n->next;
    }
    prev->next = n->next;
    p = n->list;
    i = 0;
    if (n->cnt != 0) {
        do {
            if (*p != 0xFF) {
                release_tlb_slot_page(*p * 16 + gTlbPageNodes);
                a = (char *)(*p * 16 + (gTlbPageNodes - 0x928));
                *(u16 *)(a + 0x930) = 0xFFFF;
            }
            p++;
            i++;
        } while (i < n->cnt);
    }
    send_message(arg0[2], n, 1);
}

