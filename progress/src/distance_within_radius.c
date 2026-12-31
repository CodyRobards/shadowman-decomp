/**
 * Squared-distance test between points (x0,y0,z0) and (x1,y1,z1): returns the
 * squared distance dx*dx + dy*dy + dz*dz when it is strictly less than r*r,
 * or -1.0f when the points are at or beyond radius r.
 */
f32 distance_within_radius(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1, f32 r) {
    f32 dx = x0 - x1;
    f32 dy = y0 - y1;
    f32 dz = z0 - z1;
    f32 distSq = dx * dx + dy * dy + dz * dz;

    if (distSq < r * r) {
        return distSq;
    }
    return -1.0f;
}
