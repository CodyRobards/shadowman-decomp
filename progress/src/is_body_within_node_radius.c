f32 distance_within_radius(f32, f32, s32, s32, f32, f32, f32);
s32 get_node_count(void);
extern s32 gNodes;
extern void *gBody;

/**
 * Returns 1 when the current actor body's position (in gBody, at
 * +0x24) lies within the radius (+0x10) of navigation node
 * `nodeIndex` (a gNodes entry: 0x34-byte stride, position floats
 * at +4). distance_within_radius compares squared distances and
 * returns the squared distance when inside, -1 otherwise; this
 * checks that result != 0.0f, so a body exactly at the node
 * centre also returns 0. The get_node_count() call's result is
 * unused. Called through a table.
 */
s32 is_body_within_node_radius(s32 nodeIndex) {
    s32 nodeBase;
    s8 *node;
    s8 *body;
    void **bodySlot;
    u32 index = (u8)nodeIndex;
    u32 byteOffset;
    get_node_count();
    nodeBase = gNodes;
    byteOffset = index * 0x34;
    node = (s8 *)(byteOffset + nodeBase);
    body = *(bodySlot = &gBody);
    {
    f32 bodyY = *(f32 *)(body + 0x28);
    f32 nodeRadius = *(f32 *)(node + 0x10);
    return distance_within_radius(*(f32 *)(node + 4), *(f32 *)(node + 8), *(s32 *)(node + 0xC), *(s32 *)(body + 0x24), bodyY, *(f32 *)(body + 0x2C), nodeRadius) != 0.0f;
    }
}
