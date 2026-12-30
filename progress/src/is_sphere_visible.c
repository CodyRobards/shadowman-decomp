s32 classify_sphere_vs_frustum(f32 *);
s32 get_sector_at_point();
s32 set_active_model();
extern s32 gRegionVisibleBits;
extern s32 gActiveModelId;
extern f32 gVisibilityRadiusScale;
extern s32 gCurrentLevel;
extern s32 gObjectList;
extern f32 *gView;

/**
 * Tests whether a sphere at position with the given radius is visible, applying only the checks
 * selected by bits in checks: bit 1 distance from the camera scaled by gVisibilityRadiusScale, bit 2
 * frustum classification, and bit 4 sector visibility via the active model. Returns 1 if it passes
 * every enabled check, or 0 as soon as one fails.
 */
s32 is_sphere_visible(f32 *position, f32 radius, s32 checks) {
    f32 sphere[4];
    f32 scaledRadius;
    f32 dx, dy, dz;
    s32 sectorIndex;

    if (checks & 1) {
        scaledRadius = radius * gVisibilityRadiusScale;
        dx = position[0] - gView[0];
        dy = position[1] - gView[1];
        dz = position[2] - gView[2];
        if (scaledRadius * scaledRadius < dx * dx + dy * dy + dz * dz) {
            return 0;
        }
    }
    if (checks & 2) {
        sphere[0] = position[0];
        sphere[1] = position[1];
        sphere[2] = position[2];
        sphere[3] = radius;
        if (classify_sphere_vs_frustum(sphere) & 1) {
            return 0;
        }
    }
    if ((checks & 4) && gCurrentLevel != 0 && gRegionVisibleBits != 0) {
        if (set_active_model(gObjectList, gActiveModelId, 0) == 0) {
            return 0;
        }
        sectorIndex = get_sector_at_point(position);
        if (*(u8 *)(gRegionVisibleBits + (sectorIndex >> 3)) == 0) {
            if ((1 >> (sectorIndex & 7)) & 1) {
                return 0;
            }
        }
    }
    return 1;
}

