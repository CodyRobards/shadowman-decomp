extern LevelSectorTree *gCurrentLevel;
extern LevelSectorVec3 gLevelOrigin;

/**
 * Returns the index of the level sector containing a point. Walks the
 * current level's BSP tree from node 0, taking the front or back child
 * according to which side of each node's plane the point (offset by
 * gLevelOrigin) lies on; the walk ends at a negative leaf index whose
 * complement is the sector index. Returns 0 when there is no level.
 */
s32 get_sector_at_point(LevelSectorVec3 *point)
{
    LevelSectorVec3 localPoint;
    s32 nodeIndex;
    LevelSectorNode *nodes;
    LevelSectorNode *node;
    LevelSectorPlane *planes;
    LevelSectorPlane *plane;

    localPoint.x = point->x - gLevelOrigin.x;
    localPoint.y = point->y - gLevelOrigin.y;
    localPoint.z = point->z - gLevelOrigin.z;
    nodeIndex = 0;
    if (gCurrentLevel == NULL) {
        return nodeIndex;
    }
    nodes = gCurrentLevel->nodes;
    planes = gCurrentLevel->model->planes;
    do {
        node = &nodes[nodeIndex];
        plane = &planes[node->planeIndex];
        if (plane->x * localPoint.x + plane->y * localPoint.y + plane->z * localPoint.z + plane->offset > 0.0f) {
            nodeIndex = node->frontChild;
        } else {
            nodeIndex = node->backChild;
        }
    } while (nodeIndex >= 0);
    return ~nodeIndex;
}
