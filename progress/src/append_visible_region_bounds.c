extern s32 *gVisibleRegionBounds[];
extern s16 gVisibleRegionBoundsCount;
/**
 * Record a visible region's bounds pointer (region+0xC, passed by the BSP
 * traversal in traverse_bsp_collect_faces/traverse_bsp_collect_all_faces):
 * if fewer than 0x80 entries are recorded, append it at
 * gVisibleRegionBounds[count] and bump the count. The (u16) cast on the
 * increment is load-bearing: it is what makes the compiler reload the count
 * unsigned (lhu) for the increment while the bounds check reads it signed (lh).
 */
void append_visible_region_bounds(s32 *regionBounds) {
    s16 boundsIndex;

    boundsIndex = gVisibleRegionBoundsCount;
    if (boundsIndex < 0x80) {
        gVisibleRegionBoundsCount = (u16) gVisibleRegionBoundsCount + 1;
        gVisibleRegionBounds[boundsIndex] = regionBounds;
    }
}
