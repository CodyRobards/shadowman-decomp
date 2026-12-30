#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
s32 test_point_against_plane(void *arg0, void *arg1, f32 arg2);

/**
 * Tests whether a point lies inside the triangle extruded along its normal
 * (see build_extruded_triangle_planes): the point must be within margin of
 * the base plane at hull+0x54 and on the inner side of all three side
 * planes, each widened by margin. Returns 1 only if all three side tests pass.
 */
s32 point_in_extruded_triangle(void *hull, void *point, f32 margin) {
    f32 basePlaneDistance;
    s32 sideTotal1;
    s32 sideTotal2;
    s32 sideTotal3;

    basePlaneDistance = M2C_FIELD(point, f32 *, 0) * M2C_FIELD(hull, f32 *, 0x54);
    basePlaneDistance = basePlaneDistance + M2C_FIELD(point, f32 *, 4) * M2C_FIELD(hull, f32 *, 0x58);
    basePlaneDistance = basePlaneDistance + M2C_FIELD(point, f32 *, 8) * M2C_FIELD(hull, f32 *, 0x5C);
    basePlaneDistance = basePlaneDistance - M2C_FIELD(hull, f32 *, 0x60);
    if ((f64)margin < fabs((f64)basePlaneDistance)) {
        return 0;
    }
    sideTotal1 = test_point_against_plane((u8 *)hull + 0x24, point, margin);
    sideTotal2 = sideTotal1 + test_point_against_plane((u8 *)hull + 0x34, point, margin);
    sideTotal3 = sideTotal2 + test_point_against_plane((u8 *)hull + 0x44, point, margin);
    return (s8)sideTotal3 == 3;
}
