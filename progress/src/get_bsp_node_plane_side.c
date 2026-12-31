extern float gContactQuerySphere[];
extern u8 *gCollisionNodeTable;
extern u8 *gActiveModel;

/**
 * Returns which side of a BSP node's splitting plane the contact sphere's centre lies on: -1 when the
 * plane equation (normal·centre + offset) is negative, else 1. Called by
 * traverse_bsp_for_sphere_contacts while walking the node tree.
 */
s32 get_bsp_node_plane_side(s32 nodeIndex) {
    s32 side;
    float *plane;

    plane = (float *)(*(u8 **)(gActiveModel + 0x1C) + (*(s16 *)(gCollisionNodeTable + nodeIndex * 0x22) * 0x10));
    side = -1;
    if (!(((plane[0] * gContactQuerySphere[0]) + (plane[1] * gContactQuerySphere[1]) + (plane[2] * gContactQuerySphere[2]) + plane[3]) < 0.0f)) {
        side = 1;
    }
    return side;
}

