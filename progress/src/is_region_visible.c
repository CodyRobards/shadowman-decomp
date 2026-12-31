extern u8 *gRegionVisibleBits;

/**
 * Returns whether the given region is marked visible in the gRegionVisibleBits bitmap (bit
 * regionIndex). When no bitmap is installed (pointer is NULL) every region counts as visible and it
 * returns 1.
 */
s32 is_region_visible(s32 regionIndex) {
    if (gRegionVisibleBits == 0) {
        return 1;
    }
    return gRegionVisibleBits[regionIndex >> 3] & (1 << (regionIndex & 7));
}

