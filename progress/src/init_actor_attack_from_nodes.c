typedef struct {
    u8 pad00[0xC]; s16 *nodeList; u8 pad10[0x34];
    s32 flags; s32 flags2; u8 pad4C[0x24];
    f32 position[3]; u8 pad7C[0x14];
    u16 firstNode; u8 pad92[2]; u16 remainingNodeCount; u8 pad96[6]; s16 attackMode; u8 pad9E[0x22];
    f32 bodyFloat1C; f32 attackFloatC4; u8 padC8[8]; f32 initialFloatD0; f32 bodyFloat28;
} ActorAttackState;
typedef struct { u8 pad0[4]; f32 x, y, z; u8 pad10[0x24]; } NodePosition;
typedef struct { u8 pad0[0x1C]; f32 bodyFloat1C; u8 pad20[8]; f32 bodyFloat28; } BodyAttackState;
void set_current_actor(void *body);
void restore_current_actor(void);
void commit_actor_attack(s32 arg0);
extern NodePosition *gNodes;
extern BodyAttackState *gBody;
extern ActorAttackState *gActor;

/**
 * Makes the actor belonging to the given body current, resets its attack
 * flags/mode and copies two floats from the body into it. If the actor has
 * a node list, it moves the actor to the first node, commits the attack,
 * and counts the remaining (-1-terminated) entries in the list.
 */
void init_actor_attack_from_nodes(void *body)
{
    s16 *nodeList;

    set_current_actor(body);
    nodeList = gActor->nodeList;
    gActor->initialFloatD0 = *(f32 *)0x215518;
    gActor->flags &= ~2;
    gActor->flags2 |= 0x1000;
    gActor->flags |= 0x10080;
    gActor->flags &= ~0x08000000;
    gActor->flags2 |= 0x2000;
    gActor->bodyFloat28 = gBody->bodyFloat28;
    gActor->attackFloatC4 = 0.0f;
    gActor->attackMode = 4;
    gActor->remainingNodeCount = 0;
    gActor->flags |= 4;
    gActor->bodyFloat1C = gBody->bodyFloat1C;
    if (nodeList != NULL) {
        gActor->firstNode = *nodeList;
        gActor->position[0] = gNodes[gActor->firstNode].x;
        gActor->position[1] = gNodes[gActor->firstNode].y;
        gActor->position[2] = gNodes[gActor->firstNode].z;
        gActor->flags &= ~0x40;
        commit_actor_attack(1);
        gActor->attackFloatC4 = *(f32 *)0x21551C;
        nodeList++;
        while (*nodeList != -1) {
            gActor->remainingNodeCount++;
            nodeList++;
        }
    }
    restore_current_actor();
}
