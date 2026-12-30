typedef struct 
{
  char pad[0xC];
  u32 capacity;
  u32 stride;
} QueueConfig;
extern QueueConfig gNodesHeader;
extern u32 D_8003692C;
extern s32 gNodeBucketEntries;
extern s32 gNodeBucketCounts;
extern s32 gNodes;
extern s32 gNodeBucketBase;
extern s32 gNodeBucketTotal;
s32 func_8029297C(unsigned int arg0, s32 arg1)
{
  f32 dx;
  f32 dy;
  f32 dz;
  f32 dist;
  f32 limit;
  s32 bin;
  s32 count;
  void *p0;
  void *p1; dist = (((((*((f32 *) (((char *) (gNodes + (arg0 * 0x34))) + 4))) - (*((f32 *) (((char *) ((arg1 * 0x34) + gNodes)) + 4)))) * ((*((f32 *) (((char *) (gNodes + (arg0 * 0x34))) + 4))) - (*((f32 *) (((char *) ((arg1 * 0x34) + gNodes)) + 4))))) + (((*((f32 *) (((char *) (gNodes + (arg0 * 0x34))) + 8))) - (*((f32 *) (((char *) ((arg1 * 0x34) + gNodes)) + 8)))) * ((*((f32 *) (((char *) (gNodes + (arg0 * 0x34))) + 8))) - (*((f32 *) (((char *) ((arg1 * 0x34) + gNodes)) + 8)))))) + (((*((f32 *) (((char *) (gNodes + (arg0 * 0x34))) + 0xC))) - (*((f32 *) (((char *) ((arg1 * 0x34) + gNodes)) + 0xC)))) * ((*((f32 *) (((char *) (gNodes + (arg0 * 0x34))) + 0xC))) - (*((f32 *) (((char *) ((arg1 * 0x34) + gNodes)) + 0xC)))))) * (*((f32 *) 0x2157F4)); limit = *((f32 *) 0x2157F8);
  if (!(limit <= dist))
  {
    bin = (s32) dist;
  }
  else
  {
    bin = (s32)(dist - limit);
    bin |= 0x80000000;
  }
  if (bin == 0)
  {
    bin = 1;
  }
  else
    if (((u32) bin) >= D_8003692C)
  {
    bin = D_8003692C - 1;
  }
  { u32 slot = (gNodeBucketBase + bin) % gNodesHeader.capacity;
  count = *((s32 *) (((char *) gNodeBucketCounts) + (slot * 4)));
  *((s32 *) (((char *) gNodeBucketCounts) + (slot * 4))) = count + 1;
  gNodeBucketTotal++;
  *((s32 *) (((char *) gNodeBucketEntries) + (((slot * gNodesHeader.stride) + count) * 4))) = arg1;
  }
  return 1;
}


