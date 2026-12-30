typedef struct { char pad[0x24]; f32 x; char pad2[4]; f32 z; } P;
typedef struct { char pad[4]; f32 x; f32 y; f32 z; char pad2[0x34-0x10]; } V;
typedef struct { char p0[0xC]; u16 *list; char p1[0x92-0x10]; u16 cur; char p2[0xA8-0x94]; s16 a8; char p3[0xB0-0xAA]; f32 bx, by, bz; char p4[4]; s32 c0; } S;
extern P gCamera;
extern V *gNodes;
extern S *gActor;
extern u16 D_8007B0FC;
extern f32 fabsf(f32);

/**
 * Chooses the actor's new target node: scanning the u16 node indices in gActor->list (each index into
 * the gNodes table), it keeps the candidate whose Manhattan distance in x/z from the camera beats the
 * running best (starting from the constant at 0x214464), copying that node's position into
 * gActor->bx/by/bz. If the best index differs from gActor->cur, it resets gActor->c0 and gActor->a8
 * and stores the new cur. Called from the actor update in state 0x14.
 */
void select_farthest_actor_node(void) {
    s16 candidateIndex;
    u16 *nodeList;
    u16 bestNodeIndex;
    f32 bestDistance = *(f32 *)0x214464;
    f32 distance;
    V *node;
    V *nodeTable;
    nodeList = gActor->list;
    bestNodeIndex = *nodeList++;
    candidateIndex = 0;
    nodeTable = gNodes;
    do {
        D_8007B0FC = *nodeList;
        node = (V *)((s32)(s16)D_8007B0FC * sizeof(V) + (uintptr_t)nodeTable);
        distance = fabsf(gCamera.x - node->x) + fabsf(gCamera.z - node->z);
        nodeList++;
        if (bestDistance < distance) {
            gActor->bx = node->x;
            bestDistance = distance;
            gActor->by = node->y;
            bestNodeIndex = D_8007B0FC;
            gActor->bz = node->z;
        }
        candidateIndex++;
    } while (candidateIndex < 2);
    if ((s16)bestNodeIndex != gActor->cur) {
        gActor->c0 = 0;
        gActor->a8 = 0;
        gActor->cur = bestNodeIndex;
    }
}
