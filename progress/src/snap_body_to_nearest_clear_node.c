typedef struct {
    s32 flags;
    f32 x;
    f32 y;
    f32 z;
    u8 pad10[0x24];
} LevelNode;
extern LevelNode *gNodes;
extern ShadowmanActorBody *gBody;
s16 find_nearest_clear_node(EffectVec *, s16 *, s16);

/**
 * Moves the current actor body to the nearest clear node: searches the
 * caller-supplied node-id list (arg1, arg2 ids) for the nearest node a
 * collision trace reaches (find_nearest_clear_node) and, if one is
 * found, copies that node's position into the body's position, with y
 * raised by the constant at 0x10203C. Called through a table; arg0 is
 * unused.
 */
void snap_body_to_nearest_clear_node(s32 unusedArg0, s16 *nodeIds, s16 nodeCount) {
    s16 nodeIndex;
    ShadowmanActorBody *body;
    LevelNode *node;
    f32 heightOffset;

    nodeIndex = find_nearest_clear_node((EffectVec *)&gBody->position[0], nodeIds, nodeCount);
    if (nodeIndex != -1) {
        heightOffset = *(f32 *)0x10203C;
        node = &gNodes[nodeIndex];
        body = gBody;
        body->position[0] = node->x;
        body->position[1] = node->y + heightOffset;
        body->position[2] = node->z;
    }
}
