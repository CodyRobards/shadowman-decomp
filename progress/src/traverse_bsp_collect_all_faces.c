extern float gViewPosition;
s32 collect_region_faces();
s32 append_visible_region_bounds();
extern s32 gRegionVisibleBits;
extern s32 gModelPlanes;
extern void *gCurrentLevel;

/**
 * Collect-all variant of traverse_bsp_collect_faces, used when a BSP subtree is fully inside the
 * frustum so no further clipping test is needed. Negative node ids are leaf regions: if the region's
 * bit is set in gRegionVisibleBits (or no bits are set at all), it records the region bounds and
 * collects its faces with no clipping. Non-negative ids are plane nodes: it tests the view position
 * against the node's plane (gModelPlanes[rec[0]]) and recurses far-side-first into children
 * rec[2]/rec[1].
 */
void traverse_bsp_collect_all_faces(s32 nodeIndex) {
  s32 node;
    
    s32 region;
    s32 isVisible;
    s16 *nodeRec;
    f32 *viewPos;
    s32 nearSide;
    s32 *visibleBitsBase;

    visibleBitsBase = &gRegionVisibleBits;
  node = nodeIndex;

    if (node < 0) {
        nodeIndex = ~node;
        if ((*visibleBitsBase) == 0) {
            isVisible = 1;
        } else {
            isVisible = *(u8 *)((*visibleBitsBase) + (nodeIndex >> 3)) & (1 << (nodeIndex & 7));
        }
        if (isVisible != 0) {
            region = *(s32 *)((s8 *)gCurrentLevel + 8) + (nodeIndex * 0x28);
            append_visible_region_bounds(region + 0xC, nodeIndex);
            collect_region_faces(region, 0);
        }
    } else {
        nodeRec = (s16 *)((s8 *)*(s32 *)((s8 *)gCurrentLevel + 4) + (node * 0x22));
        viewPos = &gViewPosition;
        nearSide = (((f32 *)((f32 *)((s8 *)gModelPlanes + nodeRec[0] * 0x10)))[0] * viewPos[0] + ((f32 *)((f32 *)((s8 *)gModelPlanes + nodeRec[0] * 0x10)))[1] * viewPos[1] + ((f32 *)((f32 *)((s8 *)gModelPlanes + nodeRec[0] * 0x10)))[2] * viewPos[2] + ((f32 *)((f32 *)((s8 *)gModelPlanes + nodeRec[0] * 0x10)))[3]) < 0.0f ? 0 : 1;
        if (nearSide) {
            traverse_bsp_collect_all_faces(nodeRec[2]);
            traverse_bsp_collect_all_faces(nodeRec[1]);
        } else {
            traverse_bsp_collect_all_faces(nodeRec[1]);
            traverse_bsp_collect_all_faces(nodeRec[2]);
        }
    }
}

