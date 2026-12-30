extern float gViewPosition;
s32 collect_region_faces();
s32 append_visible_region_bounds();
s32 test_bounds_against_frustum();
void traverse_bsp_collect_all_faces();
extern s32 gRegionVisibleBits;
extern s32 gModelPlanes;
extern void *gCurrentLevel;

/**
 * Recursively walks the level BSP tree collecting faces of visible regions. Negative node ids are leaf
 * regions (bit-tested against gRegionVisibleBits, frustum-tested, bounds recorded and faces
 * collected); non-negative ids are plane nodes whose children are visited far-side-first, using the
 * frustum test result to choose clip-checking versus collecting all descendants.
 */
void traverse_bsp_collect_faces(s32 nodeIndex, s32 frustumMask) {
    s32 node;
    s32 region;
    s32 isVisible;
    s32 testResult;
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
            testResult = test_bounds_against_frustum(region + 0xC, frustumMask);
            if (testResult != -1) {
                append_visible_region_bounds(region + 0xC);
                if (testResult) {
                    collect_region_faces(region, 1);
                } else {
                    collect_region_faces(region, 0);
                }
            }
        }
    } else {
        nodeRec = (s16 *)((s8 *)*(s32 *)((s8 *)gCurrentLevel + 4) + (node * 0x22));
        testResult = test_bounds_against_frustum((s8 *)nodeRec + 0xE, frustumMask);
        if (testResult != -1) {
            if (testResult) {
                viewPos = &gViewPosition;
                nearSide = (((f32 *)((f32 *)((s8 *)gModelPlanes + nodeRec[0] * 0x10)))[0] * viewPos[0] + ((f32 *)((f32 *)((s8 *)gModelPlanes + nodeRec[0] * 0x10)))[1] * viewPos[1] + ((f32 *)((f32 *)((s8 *)gModelPlanes + nodeRec[0] * 0x10)))[2] * viewPos[2] + ((f32 *)((f32 *)((s8 *)gModelPlanes + nodeRec[0] * 0x10)))[3]) < 0.0f ? 0 : 1;
                if (nearSide) {
                    traverse_bsp_collect_faces(nodeRec[2], testResult);
                    traverse_bsp_collect_faces(nodeRec[1], testResult);
                } else {
                    traverse_bsp_collect_faces(nodeRec[1], testResult);
                    traverse_bsp_collect_faces(nodeRec[2], testResult);
                }
            } else {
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
    }
}

