typedef struct
{
  s32 pad0;
  s32 pad4;
  s32 f8;
  u32 fC;
  s32 f10;
} Ctx;
typedef struct
{
  s32 flags;
  f32 x;
  f32 y;
  f32 z;
  u8 pad10[0x14];
  s32 linked[4];
} Entry;
extern Ctx gNodesHeader;
extern s32 *gNodeBucketEntries;
extern s32 *gNodeBucketCounts;
extern Entry *gNodes;
extern s32 gNodeBucketBase;
extern s32 gNodeBucketTotal;

static inline s32 isOpen(s32 to, s32 from)
{
  u32 i;
  s32 id;
  s32 t;
  for (i = 0; (id = gNodes[from].linked[i]) != -1; i++)
  {
    if (i >= 4)
      return 0;
    if (id == to)
    {
      t = gNodes[from].flags & (1 << i);
      return t == 0;
    }
  }
  return 0;
}

static inline u32 clamp(u32 v)
{
  if (v == 0)
    v = 1;
  else if (v >= gNodesHeader.fC)
    v = gNodesHeader.fC - 1;
  return v;
}

/**
 * Called through a table (no direct callers). If the directed edge fromNode->toNode is listed in
 * fromNode's linked[4] and its per-edge flag bit is clear (see isOpen), it derives a bucket key from
 * the scaled squared distance between the nodes (pairs at/over the threshold constant get the sign bit
 * set), clamps the key to [1, bucketCount-1] — the clamp is applied twice, as in the original — and
 * appends fromNode to that bucket in gNodeBucketEntries, bumping the bucket and total counts; returns
 * 1 on success, 0 when the edge is closed or unlisted.
 */
s32 register_open_node_pair(s32 toNode, s32 fromNode)
{
  f32 dx, dy, dz, d, lim;
  u32 key;
  u32 bucket;
  s32 *bucketCount;
  s32 entryIndex;
  if (isOpen(toNode, fromNode) == 1)
  {
    dx = gNodes[toNode].x - gNodes[fromNode].x;
    dy = gNodes[toNode].y - gNodes[fromNode].y;
    dz = gNodes[toNode].z - gNodes[fromNode].z;
    d = (dx * dx + dy * dy + dz * dz) * *(f32 *)0x2157FC;
    lim = *(f32 *)0x215800;
    if (!(lim <= d))
      key = (s32)d;
    else {
      key = (s32)(d - lim);
      key |= 0x80000000;
    }
    if (key == 0)
      key = 1;
    else if (key >= gNodesHeader.fC)
      key = gNodesHeader.fC - 1;
    if (key == 0)
      key = 1;
    else if (key >= gNodesHeader.fC)
      key = gNodesHeader.fC - 1;
    bucket = (gNodeBucketBase + key) % gNodesHeader.fC;
    bucketCount = (s32 *) (bucket * 4 + (s32) gNodeBucketCounts);
    entryIndex = *bucketCount;
    entryIndex = *bucketCount;
    *bucketCount = entryIndex + 1;
    gNodeBucketTotal += 1;
    gNodeBucketEntries[bucket * gNodesHeader.f10 + entryIndex] = fromNode;
    return 1;
  }
  return 0;
}

