/* identical to alLink in PENNY RACERS (local match library) (matched), with its names changed by decompdecomp */
/* identical to alLink in V-RALLY-PAL (local match library) (matched), with its names changed by decompdecomp */

/* Libaudio doubly-linked list node: the first two words of every queued
 * audio buffer/event struct. prev holds the address of the slot that points
 * at this node (the head slot, or the predecessor's next field). */
struct ALLink {
    struct ALLink *next;
    struct ALLink **prev;
};

/**
 * Inserts node at the head of the doubly-linked list whose head pointer is
 * *headSlot: node takes the old head as its next and headSlot as its prev,
 * the old head (if any) gets its prev set from node, and *headSlot becomes
 * node. Generic over all libaudio list element types, which share this
 * prefix. The cast in the old-head link below is as in the matched SDK
 * source and is required for the match.
 */
void alLink(struct ALLink *node, struct ALLink **headSlot) {
    node->next = *headSlot;
    node->prev = headSlot;
    if (*headSlot) {
        (*headSlot)->prev = (struct ALLink **)node;
    }
    *headSlot = node;
}
