typedef struct { s32 pad0; s32 pad4; s32 f8; u32 fC; s32 f10; } Ctx;
extern Ctx gNodesHeader;
extern s32 *gNodeBucketEntries;
extern u32 *gNodeBucketCounts;
extern u32 gNodeBucketBase;
extern s32 *gNodeGoalDistances;
extern s32 gNodeBucketTotal;
u32 dispatch_node_neighbours(s32);
/**
 * Drains one distance bucket of the node pathfinding queue: slot is gNodeBucketBase modulo the bucket
 * count, its entries are read from gNodeBucketEntries, the bucket count is zeroed and subtracted from
 * gNodeBucketTotal, then each node id still unvisited (gNodeGoalDistances[id] == -1) is stamped with
 * the current distance gNodeBucketBase and expanded via dispatch_node_neighbours. Returns how many entries the
 * bucket held.
 */
s32 process_current_distance_bucket(void)
{
  u32 bucketIndex;
  u32 count;
  u32 entryIndex;
  s32 *bucketEntries;
  s32 nodeId;
  s32 stride;
  bucketIndex = gNodeBucketBase % gNodesHeader.fC;
  entryIndex = 0;
  stride = gNodesHeader.f10;
  count = gNodeBucketCounts[bucketIndex];
  gNodeBucketCounts[bucketIndex] = 0;
  gNodeBucketTotal -= count;
  bucketEntries = &gNodeBucketEntries[bucketIndex * stride];
  for (; entryIndex < count; entryIndex++)
  {
    nodeId = bucketEntries[entryIndex];
    if (gNodeGoalDistances[nodeId] == -1)
    {
      gNodeGoalDistances[nodeId] = gNodeBucketBase;
      dispatch_node_neighbours(nodeId);
    }
  }
  return count;
}

