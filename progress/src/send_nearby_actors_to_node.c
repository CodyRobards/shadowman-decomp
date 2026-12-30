f32 distance_sq_between_points();
void send_actor_to_node(void *, void *, s16);
extern s32 gTeamListHeads;

/* One entry in a team list (gTeamListHeads[team]): links to the next entry
 * at +0x00 and holds the actor object at +0x08. */
typedef struct TeamListNode {
    struct TeamListNode *next;
    void *unk4;
    void *actorObject;
} TeamListNode;

/**
 * Send every teammate near this actor off to this actor's node. Walks the
 * team list for the actor's team byte (at +0x71, indexing gTeamListHeads and
 * following the head pointer stored there); for each listed actor whose
 * position (at +0x24) is within squared distance maxDistSq of this actor's
 * position, calls send_actor_to_node with that actor, this actor's position
 * pointer and this actor's node index (s16 at +0x7C). Returns 1 if at least
 * one teammate was sent, else 0. Called by the actor update states (turn,
 * lift, sliding door, rise, ...) when an actor reaches a node its teammates
 * should also head for.
 */
s32 send_nearby_actors_to_node(void *actor, f32 maxDistSq) {
    void *actorPosition;
    s32 anySent;
    TeamListNode *teamNode;
    void *teammate;

    teamNode = (TeamListNode *)*(s32 *)*(s32 *)(((*(s8 *)((char *)(actor) + 0x71)) * 4) + gTeamListHeads);
    anySent = 0;
    if (teamNode != NULL) {
        actorPosition = (void *)((char *)actor + 0x24);
loop_2:
        if (teamNode->next != NULL) {
            teammate = teamNode->actorObject;
            if (distance_sq_between_points((char *)teammate + 0x24, actorPosition) < maxDistSq) {
                send_actor_to_node(teammate, actorPosition, (*(s16 *)((char *)actor + 0x7C)));
                anySent = 1;
            }
            teamNode = teamNode->next;
            if (teamNode != NULL) {
                goto loop_2;
            }
        }
    }
    return anySent;
}
