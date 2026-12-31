typedef struct 
{
  s32 pad0;
  s32 pad4;
  s32 f8;
  s32 fC;
  s32 f10;
} Ctx;
extern Ctx gNodesHeader;
extern s32 gNodeBucketEntries;
extern s32 gNodeBucketCounts;
extern s32 gNodeBucketBase;
extern s32 gNodeGoalDistances;
s32 memBlockAllocZeroed(s32, s32, s32);
inline static int inline_fn()
{
  return gNodesHeader.fC * 4;
}

s32 allocate_node_distance_buckets(void)
{
  gNodeBucketEntries = memBlockAllocZeroed(gNodesHeader.f10 * inline_fn(), 2, 0);
  gNodeBucketBase = 0;
  gNodeGoalDistances = memBlockAllocZeroed(gNodesHeader.f8 << 2, 2, 0);
  gNodeBucketCounts = memBlockAllocZeroed(gNodesHeader.fC << 2, 2, 0);
  return 1;
}


