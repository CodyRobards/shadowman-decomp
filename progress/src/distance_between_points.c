extern f32 sqrtf(f32);
/** Euclidean distance between two 3D points: sqrt of the summed squared
 *  axis differences. Used by actors, cameras and moving platforms to
 *  test how far apart two world positions are. */
f32 distance_between_points(ActorTurnVec3 *firstPoint, ActorTurnVec3 *secondPoint) {
    f32 dx = firstPoint->x - secondPoint->x;
    f32 dy = firstPoint->y - secondPoint->y;
    f32 dz = firstPoint->z - secondPoint->z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}
