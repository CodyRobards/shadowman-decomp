typedef struct {
    u8 pad00[0xC];
    u32 capacity;
    u32 stride;
} NodeBucketConfig;
typedef struct {
    s32 flags;
    f32 x;
    f32 y;
    f32 z;
    u8 pad10[0x14];
    s32 linked[4];
} LevelNodeEntry;
extern NodeBucketConfig gNodesHeader;
extern s32 gNodeBucketCapacity;
extern s32 *gNodeBucketEntries;
extern s32 *gNodeBucketCounts;
extern LevelNodeEntry *gNodes;
extern s32 gNodeBucketBase;
extern s32 gNodeBucketTotal;
/**
 * Appends fromNode to the distance bucket for the node pair
 * (toNode, fromNode), and returns 1. The bucket key is derived from the
 * scaled squared distance between the two nodes' positions (nodes are
 * 0x34-byte records at +4/+8/+0xC): pairs below the limit constant at
 * 0x2157F8 use the truncated scaled distance, pairs at or over it use
 * (distance - limit) with the sign bit set. The key is clamped to
 * [1, gNodeBucketCapacity-1], reduced modulo the bucket capacity after
 * adding gNodeBucketBase, and fromNode is stored at that slot's next
 * free entry, bumping the slot count and gNodeBucketTotal.
 * gNodeBucketCapacity is the separate symbol for the capacity word at
 * gNodesHeader+0xC -- kept apart from the gNodesHeader.capacity member
 * the original codegen loads, as in register_open_node_pair.
 */
s32 register_node_in_distance_bucket(unsigned int toNode, s32 fromNode)
{
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 limit;
    s32 bin;
    s32 count;
    u32 slot;
    dx = gNodes[toNode].x - gNodes[fromNode].x;
    dy = gNodes[toNode].y - gNodes[fromNode].y;
    dz = gNodes[toNode].z - gNodes[fromNode].z;
    dist = (dx * dx + dy * dy + dz * dz) * *(f32 *)0x2157F4;
    limit = *(f32 *)0x2157F8;
    if (!(limit <= dist))
    {
        bin = (s32)dist;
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
    else if (((u32)bin) >= gNodeBucketCapacity)
    {
        bin = gNodeBucketCapacity - 1;
    }
    slot = (gNodeBucketBase + bin) % gNodesHeader.capacity;
    count = gNodeBucketCounts[slot];
    gNodeBucketCounts[slot] = count + 1;
    gNodeBucketTotal++;
    gNodeBucketEntries[(slot * gNodesHeader.stride) + count] = fromNode;
    return 1;
}
