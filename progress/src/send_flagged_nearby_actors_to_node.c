extern f32 distance_sq_between_points(void *, void *);
extern void send_actor_to_node(void *actorObject, void *senderPosition, s16 nodeIndex);

/* Sender body: its position at +0x24, the area/team id byte at +0x71
 * selecting its team list, and its own current node index (short) at
 * +0x7C, which nearby actors are sent to. */
typedef struct {
    u8 pad00[0x24];
    f32 position[3];
    u8 pad30[0x71 - 0x30];
    s8 currentAreaId;
    u8 pad72[0x7C - 0x72];
    s16 nodeIndex;
} SenderBody;

/* Info block hanging off an actor object at +0x6C: the flag word
 * whose bit 0x40 marks the actor as sendable. */
typedef struct {
    u8 pad00[0x48];
    u32 flags;
} ActorInfo;

/* Actor object in a team list: position at +0x24 and its info block
 * pointer at +0x6C. */
typedef struct TeamActorObject {
    u8 pad00[0x24];
    f32 position[3];
    u8 pad30[0x6C - 0x30];
    ActorInfo *info;
} TeamActorObject;

/* Team list node: next node at +0x0, actor object at +0x8. A node
 * whose next is NULL is the list terminator and is not processed. */
typedef struct TeamNode {
    struct TeamNode *next;
    s32 pad04;
    TeamActorObject *object;
} TeamNode;

/* Word at 0x80030C5C points to an array of team-list head pointers,
 * indexed by a body's current area id. */
extern TeamNode ***gTeamListHeads;

/**
 * Sends every flagged (info flags bit 0x40) actor on the sender's
 * team list whose position is within maxDistSq (squared distance)
 * of the sender to the sender's own node. Returns 1 if any actor
 * was sent, else 0. Callers pass a squared-distance limit.
 */
s32 send_flagged_nearby_actors_to_node(SenderBody *sender, f32 maxDistSq) {
    s32 sent;
    void *senderPosition;
    TeamActorObject *actorObject;
    s32 result;
    TeamNode *node;

    node = *gTeamListHeads[sender->currentAreaId];
    sent = 0;
    if (node != NULL) {
        senderPosition = sender;
        senderPosition = (char *)senderPosition + 0x24;
loop_2:
        result = sent;
        if (node->next != NULL) {
            actorObject = node->object;
            if ((actorObject->info->flags & 0x40) &&
                (distance_sq_between_points(actorObject->position, senderPosition) < maxDistSq)) {
                send_actor_to_node(actorObject, senderPosition, sender->nodeIndex);
                sent = 1;
            }
            node = node->next;
            if (node == NULL) {
                goto block_7;
            }
            goto loop_2;
        }
    } else {
block_7:
        result = sent;
    }
    return sent;
}
