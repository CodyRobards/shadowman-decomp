extern s32 transform_vector(f32, f32, f32, f32 *, void *);
extern u8 *gView;

/**
 * Classify a sphere (centre xyz plus radius sphere[3]) against the view frustum: 1 = outside or
 * behind, 2 = intersecting a frustum plane, 4 = fully inside. The centre is taken relative to the view
 * position and transformed into view space; the vertical plane tests are scaled by the view's x/y
 * ratio at gView+0xCC/D0.
 */
s32 classify_sphere_vs_frustum(f32 *sphere) {
    f32 viewPos[3];
    f32 radius;
    f32 ratio;
    f32 scaledRadius;
    s32 ret;
    ret = 1;
    transform_vector(sphere[0] - ((f32 *)gView)[0], sphere[1] - ((f32 *)gView)[1], sphere[2] - ((f32 *)gView)[2], viewPos, gView + 0x3C);
    radius = sphere[3];
    if (viewPos[2] + radius <= 0.0f) {
        return 1;
    }
    scaledRadius = radius * *(f32 *)0x202290;
    if (viewPos[2] < fabs(viewPos[0]) - scaledRadius) {
        return 1;
    }
    ratio = *(f32 *)(gView + 0xCC) / *(f32 *)(gView + 0xD0);
    if (viewPos[2] < fabs(viewPos[1]) - scaledRadius * ratio) {
        return 1;
    }
    if (viewPos[2] < fabs(viewPos[0]) + scaledRadius) {
        return 2;
    }
    if (viewPos[2] < fabs(viewPos[1]) + scaledRadius * ratio) {
        return 2;
    }
    return 4;
}
