typedef struct
{
  s32 pad0;
  s32 pad4;
  s32 nodeCount;
  s32 bucketCount;
  s32 bucketStride;
} Ctx;
extern Ctx gNodesHeader;
extern s32 D_8003693C;
extern s32 *gNodeBucketCounts;
extern s32 gNodeBucketBase;
extern s32 *gNodeGoalDistances;
extern s32 gNodeBucketTotal;
void *set_mem(void *, s32, s32);
s32 process_current_distance_bucket(void);
s32 dispatch_node_neighbours(s32);

/**
 * Breadth-first search over the node graph starting at goalNode (callers
 * pass a depth limit of 0x23): if goalNode is out of range it returns,
 * otherwise it fills gNodeGoalDistances with -1 and zeroes the
 * distance-bucket counts, stamps the goal's distance 0, expands its
 * neighbours, then drains successive distance buckets (up to maxDepth
 * decrementing steps or until the bucket queue empties) so every reachable
 * node's distance from the goal is recorded for pathfinding.
 */
void build_node_distances_from_goal(s16 goalNode, s16 maxDepth)
{
  if ((goalNode < 0) || (((u32) goalNode) >= ((u32) gNodesHeader.nodeCount)))
  {
    return;
  }
  set_mem(gNodeGoalDistances, -1, gNodesHeader.nodeCount * 4);
  set_mem(gNodeBucketCounts, 0, gNodesHeader.bucketCount * 4);
  gNodeBucketBase = 0;
  D_8003693C = goalNode;
  gNodeGoalDistances[goalNode] = 0;
  dispatch_node_neighbours(goalNode);
  while (gNodeBucketTotal && --maxDepth > 0)
  {
    gNodeBucketBase++;
    process_current_distance_bucket();
  }
}
