extern f32 D_8005E8F8[];
extern void *gVisibleRegionBounds[];
extern s16 gVisibleRegionBoundsCount;

s32 point_hits_box_list(f32 *arg0, f32 arg1) {
    s32 xmin, xmax, ymin, ymax, zmin, zmax;
    f32 x, y, z;
    s16 n;
    s16 i;
    s16 *rec;

    x = arg0[0] - D_8005E8F8[0];
    xmin = (s32)(x - arg1);
    xmax = (s32)(x + arg1);
    y = arg0[1] - D_8005E8F8[1];
    ymin = (s32)(y - arg1);
    ymax = (s32)(y + arg1);
    z = arg0[2] - D_8005E8F8[2];
    zmin = (s32)(z - arg1);
    zmax = (s32)(z + arg1);

    n = gVisibleRegionBoundsCount;
    i = 0;
    if (n > 0) {
        do {
            rec = gVisibleRegionBounds[i];
            if (rec[0] < (s16)xmax && (s16)xmin < rec[1] && rec[2] < (s16)ymax &&
                (s16)ymin < rec[3] && rec[4] < (s16)zmax && (s16)zmin < rec[5]) {
                return 1;
            }
            i++;
        } while (i < n);
    }
    return 0;
}
