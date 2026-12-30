typedef struct { s32 pad0; s32 pad4; s32 f8; u32 fC; s32 f10; } Ctx;
extern Ctx gNodesHeader;
extern s32 *gNodeBucketEntries;
extern u32 *gNodeBucketCounts;
extern u32 gNodeBucketBase;
extern s32 *gNodeGoalDistances;
extern s32 gNodeBucketTotal;
u32 func_80292CDC(s32);
s32 process_current_distance_bucket(void)
{
  u32 slot;
  u32 count;
  u32 i;
  s32 *list;
  s32 id;
  s32 stride;
  slot = gNodeBucketBase % gNodesHeader.fC;
  i = 0;
  stride = gNodesHeader.f10;
  count = gNodeBucketCounts[slot];
  gNodeBucketCounts[slot] = 0;
  gNodeBucketTotal -= count;
  list = &gNodeBucketEntries[slot * stride];
  for (; i < count; i++)
  {
    id = list[i];
    if (gNodeGoalDistances[id] == -1)
    {
      gNodeGoalDistances[id] = gNodeBucketBase;
      func_80292CDC(id);
    }
  }
  return count;
}

