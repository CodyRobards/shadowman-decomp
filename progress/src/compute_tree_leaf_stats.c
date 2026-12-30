typedef struct { u16 firstEntity; u16 entityCount; u16 minVertexValue; u16 vertexRange; s16 totalVertexCount; u8 padA[0x1E]; } LevelLeafNode;
typedef struct { u8 vertexCount; u8 pad1[5]; u16 firstVertex; u8 pad8[10]; } ModelEntity;
typedef struct { u16 value; u16 pad[2]; } VertexValue;
typedef struct { s16 pad0; s16 left; s16 right; u8 pad6[0x1C]; } LevelTreeNode;
typedef struct { u8 pad0[4]; LevelTreeNode *trees; LevelLeafNode *nodes; } LevelTreeSet;
typedef struct { u8 pad0[0x14]; ModelEntity *entities; u8 pad18[8]; VertexValue *vertices; } ActiveModel;
extern s32 gTreeWalkTotalEntityCount;
extern u32 gTreeWalkMaxVertexValue;
extern LevelTreeSet *gCurrentLevel;
extern u32 gTreeWalkMinVertexValue;
extern s32 gTreeWalkFirstEntityIndex;
extern s32 gMaxVertexRange;
extern ActiveModel *gActiveModel;
extern u8 gMaxVertexRangeLocked;

/**
 * Walks one level tree: a non-negative reference recurses into its left and right subtrees, while a
 * negative reference encodes a leaf node (~ref into the level's node array). For a leaf it scans every
 * vertex value of every entity in the node, stores the node's minimum, range (max-min+1) and total
 * vertex count, and accumulates the per-tree globals the caller resets and harvests afterwards: first
 * entity index, total entity count, global min/max vertex values, and the largest node range (while
 * gMaxVertexRangeLocked is still 0, i.e. before the transition vertex buffers are sized from it).
 */
void compute_tree_leaf_stats(s32 nodeRef)
{
    s16 total = 0;
    if (nodeRef < 0) {
        LevelLeafNode *node = &gCurrentLevel->nodes[~nodeRef];
        ModelEntity *entity;
        u32 minVertexValue, maxVertexValue;
        s32 entityIndex, vertexIndex;
        if (gTreeWalkFirstEntityIndex == -1) {
            gTreeWalkFirstEntityIndex = node->firstEntity;
        }
        minVertexValue = 100000;
        entityIndex = 0;
        maxVertexValue = 0;
        gTreeWalkTotalEntityCount += node->entityCount;
        entity = &gActiveModel->entities[node->firstEntity];
        for (; entityIndex < node->entityCount; entity++, entityIndex++) {
            VertexValue *vertex = &gActiveModel->vertices[entity->firstVertex];
            for (vertexIndex = 0; vertexIndex < entity->vertexCount; vertex++, vertexIndex++) {
                if (vertex->value < minVertexValue) {
                    minVertexValue = vertex->value;
                }
                if (maxVertexValue < vertex->value) {
                    maxVertexValue = vertex->value;
                }
            }
            total += entity->vertexCount;
        }
        node->minVertexValue = minVertexValue;
        node->vertexRange = maxVertexValue - minVertexValue + 1;
        node->totalVertexCount = total;
        if (minVertexValue < gTreeWalkMinVertexValue) {
            gTreeWalkMinVertexValue = minVertexValue;
        }
        if (gTreeWalkMaxVertexValue < maxVertexValue) {
            gTreeWalkMaxVertexValue = maxVertexValue;
        }
        if (gMaxVertexRange < node->vertexRange) {
            if (gMaxVertexRangeLocked == 0) {
                gMaxVertexRange = node->vertexRange;
            }
        }
    } else {
        compute_tree_leaf_stats(gCurrentLevel->trees[nodeRef].left);
        compute_tree_leaf_stats(gCurrentLevel->trees[nodeRef].right);
    }
}
