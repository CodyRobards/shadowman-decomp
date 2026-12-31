typedef struct {
    s32 pad00;
    s32 pad04;
    s32 count;
    s32 capacity;
    s32 stride;
} NodeBucketSizes;
extern NodeBucketSizes gNodesHeader;
extern s32 *gNodeBucketEntries;
extern s32 *gNodeBucketCounts;
extern s32 gNodeBucketBase;
extern s32 *gNodeGoalDistances;
s32 mem_block_alloc_zeroed(s32, s32, s32);

inline static s32 bucket_capacity_bytes(void)
{
    return gNodesHeader.capacity * 4;
}

/**
 * Allocates the node distance-bucket arrays sized from the node-file
 * header (gNodesHeader, filled by load_level_nodes): entries holds
 * stride*capacity node ids (stride entries per bucket), counts holds
 * one count per bucket (capacity), and goal distances one per node
 * (count); each element is one word. Resets the bucket base to 0 and
 * returns 1.
 */
s32 allocate_node_distance_buckets(void)
{
    gNodeBucketEntries = (s32 *)mem_block_alloc_zeroed(gNodesHeader.stride * bucket_capacity_bytes(), 2, 0);
    gNodeBucketBase = 0;
    gNodeGoalDistances = (s32 *)mem_block_alloc_zeroed(gNodesHeader.count << 2, 2, 0);
    gNodeBucketCounts = (s32 *)mem_block_alloc_zeroed(gNodesHeader.capacity << 2, 2, 0);
    return 1;
}
