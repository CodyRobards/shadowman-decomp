typedef struct 
{
  s32 pad0;
  s32 pad4;
  s32 f8;
  s32 fC;
  s32 f10;
} Ctx;
extern Ctx gNodesHeader;
extern s32 D_8003693C;
extern s32 gNodeBucketCounts;
extern s32 gNodeBucketBase;
extern s32 gNodeGoalDistances;
extern s32 gNodeBucketTotal;
s32 setMem(s32, s32, s32);
s32 process_current_distance_bucket(void);
s32 func_80292CDC(s32);
void build_node_distances_from_goal(s16 a, s16 b)
{
  if ((a < 0) || (((u32) a) >= ((u32) gNodesHeader.f8)))
  {
    return;
  }
  setMem(gNodeGoalDistances, -1, gNodesHeader.f8 * 4);
  setMem(gNodeBucketCounts, 0, gNodesHeader.fC * 4);
  gNodeBucketBase = 0;
  D_8003693C = a;
  ((s32 *) gNodeGoalDistances)[a] = 0;
  func_80292CDC(a);
  while (gNodeBucketTotal && --b > 0)
  {
    gNodeBucketBase++;
    process_current_distance_bucket();
  }
}

