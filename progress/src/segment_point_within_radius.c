#define SEGMENT_PARAM_MAX (*(f32 *)0x20279C)
typedef struct { f32 x, y, z; } SegmentPoint;

/**
 * Tests whether a point lies within a swept segment: true if the point is
 * within (startRadius + pointRadius) of either endpoint, or within that
 * combined radius of the closest point on the segment between them.
 * Used by the effect/actor sweep contact checks. Returns 1 on a hit.
 */
s32 segment_point_within_radius(SegmentPoint *segmentStart, SegmentPoint *segmentEnd, f32 startRadius, SegmentPoint *point, f32 pointRadius) {
    f32 combinedRadiusSq;
    f32 segmentDX, segmentDY, segmentDZ;
    f32 deltaX, deltaY, deltaZ;
    f32 segmentLengthSq;
    f32 projectionT;

    combinedRadiusSq = pointRadius + startRadius;
    combinedRadiusSq *= combinedRadiusSq;
    segmentDY = segmentEnd->y - segmentStart->y;
    segmentDZ = segmentEnd->z - segmentStart->z;
    deltaY = point->y - segmentEnd->y;
    deltaZ = point->z - segmentEnd->z;
    deltaX = point->x - segmentEnd->x;
    segmentDX = segmentEnd->x - segmentStart->x;
    segmentLengthSq = segmentDX * segmentDX + segmentDY * segmentDY + segmentDZ * segmentDZ;
    if (deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ < combinedRadiusSq) {
        return 1;
    }
    deltaX = point->x - segmentStart->x;
    deltaY = point->y - segmentStart->y;
    deltaZ = point->z - segmentStart->z;
    if (deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ < combinedRadiusSq) {
        return 1;
    }
    if (segmentLengthSq == 0.0f) {
        projectionT = deltaX * segmentDX + deltaY * segmentDY + deltaZ * segmentDZ;
    } else {
        projectionT = (deltaX * segmentDX + deltaY * segmentDY + deltaZ * segmentDZ) / segmentLengthSq;
    }
    if (projectionT < 0.0f || projectionT > SEGMENT_PARAM_MAX) {
        return 0;
    }
    deltaX = segmentStart->x + segmentDX * projectionT;
    deltaY = segmentStart->y + segmentDY * projectionT;
    deltaZ = segmentStart->z + segmentDZ * projectionT;
    deltaX = point->x - deltaX;
    deltaY = point->y - deltaY;
    deltaZ = point->z - deltaZ;
    return deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ < combinedRadiusSq;
}
