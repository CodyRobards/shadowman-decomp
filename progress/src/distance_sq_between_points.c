/**
 * Squared distance between two 3D points.
 *
 * Returns (a - b) dot (a - b) without the square root, for cheap
 * distance comparisons. Callers compare the result against a squared
 * range (for example retire_object_when_near_camera) or a sound
 * entry's squared inner distance.
 */
f32 distance_sq_between_points(EffectVec *a, EffectVec *b)
{
    f32 dx;
    f32 dy;
    f32 dz;

    dx = a->x - b->x;
    dy = a->y - b->y;
    dz = a->z - b->z;
    return (dx * dx) + (dy * dy) + (dz * dz);
}
