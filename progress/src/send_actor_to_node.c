typedef struct { f32 x, y, z; } Vec3f_759FC;
typedef struct {
    u8 pad00[0x16];
    u16 reachedNode;
    u8 pad18[2];
    s16 targetNodeIndex;
    u8 pad1C[4];
    s16 linkedNode20;
    u8 pad22[0x19];
    u8 currentState;
    u8 savedMode;
    u8 pad3D[7];
    s32 flags44;
    s32 flags48;
    u8 pad4C[8];
    u8 cooldown;
    u8 pad55[0x14];
    u8 unk69;
    u8 pad6A[6];
    Vec3f_759FC dest;
} ActorNode_759FC;
typedef struct { s32 unk00; Vec3f_759FC position; u8 pad10[0x24]; } PathNode_759FC;
typedef struct { u8 pad00[0x6C]; ActorNode_759FC *actor; } ActorObject_759FC;
extern ActorObject_759FC *gBody;
extern ActorNode_759FC *gActor;
extern PathNode_759FC *gNodes;
void commit_actor_attack(s32);

/**
 * Sends one actor to path node nodeIndex. Makes actorObject the current
 * body/actor, then -- unless the actor is in state 0, 13 or 14 -- arms it
 * to advance to the node: if it is not already busy (flags48 bit 0x800
 * clear) and has no linked node pending, it records nodeIndex as its
 * reached, target and linked node, sets its destination to the node's
 * position, sets mode 3 (the advance_actor_to_target_node mode), flags
 * 0x40/0x200, commits attack state 5 and sets the cooldown. The
 * sender-object argument is unused; early-out states leave gBody set to
 * actorObject. Called by send_nearby_actors_to_node for each nearby
 * teammate, with the sender's own node index.
 */
void send_actor_to_node(ActorObject_759FC *actorObject, void *senderPosition, s16 nodeIndex) {
    u8 pad[0x50];
    ActorObject_759FC *saved = gBody;
    gBody = actorObject;
    gActor = actorObject->actor;
    switch (gActor->currentState) {
    case 0:
    case 13:
    case 14:
        break;
    default:
        if (!(gActor->flags48 & 0x800) && gActor->linkedNode20 == -1) {
            if (nodeIndex != 0) {
                PathNode_759FC *node;
                PathNode_759FC *base;
                gActor->flags48 |= 0x80000;
                gActor->unk69 = 0x64;
                base = gNodes;
                node = (PathNode_759FC *)(nodeIndex * sizeof(PathNode_759FC) + (s32)base);
                gActor->reachedNode = nodeIndex;
                gActor->targetNodeIndex = nodeIndex;
                gActor->linkedNode20 = nodeIndex;
                gActor->dest.x = node->position.x;
                gActor->dest.y = node->position.y;
                gActor->dest.z = node->position.z;
                gActor->dest.x = node->position.x;
                gActor->dest.y = node->position.y;
                gActor->dest.z = node->position.z;
                gActor->flags44 |= 0x40;
                gActor->flags48 |= 0x200;
                gActor->savedMode = 3;
                commit_actor_attack(5);
                gActor->cooldown = 1;
            }
        }
        gBody = saved;
        break;
    }
}
