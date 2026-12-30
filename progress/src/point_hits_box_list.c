extern f32 gCameraPositionCopy[];
extern void *gVisibleRegionBounds[];
extern s16 gVisibleRegionBoundsCount;

/**
 * Tests a point against the visible-region box list: it makes the point camera-relative by subtracting
 * gCameraPositionCopy, expands it into an integer axis-aligned box reaching halfExtent to each side,
 * and returns 1 if that box overlaps any of the s16 boxes in gVisibleRegionBounds (each record is
 * xmin,xmax,ymin,ymax,zmin,zmax), otherwise 0.
 */
s32 point_hits_box_list(f32 *point, f32 halfExtent) {
    s32 xmin, xmax, ymin, ymax, zmin, zmax;
    f32 x, y, z;
    s16 boxCount;
    s16 i;
    s16 *box;

    x = point[0] - gCameraPositionCopy[0];
    xmin = (s32)(x - halfExtent);
    xmax = (s32)(x + halfExtent);
    y = point[1] - gCameraPositionCopy[1];
    ymin = (s32)(y - halfExtent);
    ymax = (s32)(y + halfExtent);
    z = point[2] - gCameraPositionCopy[2];
    zmin = (s32)(z - halfExtent);
    zmax = (s32)(z + halfExtent);

    boxCount = gVisibleRegionBoundsCount;
    i = 0;
    if (boxCount > 0) {
        do {
            box = gVisibleRegionBounds[i];
            if (box[0] < (s16)xmax && (s16)xmin < box[1] && box[2] < (s16)ymax &&
                (s16)ymin < box[3] && box[4] < (s16)zmax && (s16)zmin < box[5]) {
                return 1;
            }
            i++;
        } while (i < boxCount);
    }
    return 0;
}
