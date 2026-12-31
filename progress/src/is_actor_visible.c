s32 get_sector_at_point(LevelSectorVec3 *);
s32 set_active_model();
extern u8 *gRegionVisibleBits;
extern s32 gActiveModelId;
extern void *gCurrentLevel;
extern s32 gObjectList;

/**
 * Returns 1 when the sector containing point is visible: with no level
 * or no visibility bits every sector counts as visible; otherwise it
 * activates the current model (returning 0 if that fails) and tests
 * the sector's bit in the gRegionVisibleBits bitmap.
 */
s32 is_actor_visible(LevelSectorVec3 *point) {
    s32 sectorIndex;
    s32 visibleByte;

    if ((gCurrentLevel == 0) || (gRegionVisibleBits == 0)) {
        return 1;
    }
    if (set_active_model(gObjectList, gActiveModelId, 0) == 0) {
        return 0;
    }
    sectorIndex = get_sector_at_point(point);
    visibleByte = gRegionVisibleBits[sectorIndex >> 3];
    return (visibleByte >> (sectorIndex & 7)) & 1;
}
