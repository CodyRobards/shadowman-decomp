s32 classify_sphere_vs_frustum(f32 *);
s32 get_sector_at_point();
s32 set_active_model();
extern s32 gRegionVisibleBits;
extern s32 gActiveModelId;
extern f32 gVisibilityRadiusScale;
extern s32 gCurrentLevel;
extern s32 gObjectList;
extern f32 *gView;

s32 func_802329F0(f32 *arg0, f32 arg1, s32 arg2) {
    f32 sp10[4];
    f32 r;
    f32 dx, dy, dz;
    s32 n;

    if (arg2 & 1) {
        r = arg1 * gVisibilityRadiusScale;
        dx = arg0[0] - gView[0];
        dy = arg0[1] - gView[1];
        dz = arg0[2] - gView[2];
        if (r * r < dx * dx + dy * dy + dz * dz) {
            return 0;
        }
    }
    if (arg2 & 2) {
        sp10[0] = arg0[0];
        sp10[1] = arg0[1];
        sp10[2] = arg0[2];
        sp10[3] = arg1;
        if (classify_sphere_vs_frustum(sp10) & 1) {
            return 0;
        }
    }
    if ((arg2 & 4) && gCurrentLevel != 0 && gRegionVisibleBits != 0) {
        if (set_active_model(gObjectList, gActiveModelId, 0) == 0) {
            return 0;
        }
        n = get_sector_at_point(arg0);
        if (*(u8 *)(gRegionVisibleBits + (n >> 3)) == 0) {
            if ((1 >> (n & 7)) & 1) {
                return 0;
            }
        }
    }
    return 1;
}

