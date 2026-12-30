f32 compute_slerp_sin_weight(f32, f32);

typedef struct { f32 x, y, z, w; } Quat;

/**
 * Spherical-linearly interpolates between the start and end quaternions at
 * blend (clamped to the endpoints when blend <= 0 or >= 1, and taking the
 * shortest arc by negating the end quaternion when the dot product is
 * negative), writing the result to result. When the quaternions are nearly
 * parallel it falls back to plain linear interpolation. Used to blend
 * skeletal animation keyframe rotations.
 */
void quat_slerp(Quat *start, Quat *end, Quat *result, f32 blend)
{
    f32 startX, startY, startZ, startW;
    f32 one;
    f32 endX, endY, endZ, endW;
    f32 dot;
    f32 sinSq;
    f32 weightEnd, weightStart, normalizeScale;

    if (blend <= 0.0f) {
        *result = *start;
        return;
    }
    one = *(f32 *)0x2026A0;
    if (blend >= one) {
        *result = *end;
        return;
    }
    endX = end->x;
    startX = start->x;
    endY = end->y;
    startY = start->y;
    endZ = end->z;
    startZ = start->z;
    endW = end->w;
    startW = start->w;
    dot = startX * endX + startY * endY + startZ * endZ + startW * endW;
    if (dot < 0.0f) {
        dot = -dot;
        do {
            endX = -endX;
            endY = -endY;
            endZ = -endZ;
            endW = -endW;
        } while (0);
    }
    sinSq = one - dot * dot;
    if (sinSq > *(f32 *)0x2026A4) {
        weightEnd = compute_slerp_sin_weight(sinSq, blend);
        weightStart = compute_slerp_sin_weight(sinSq, one - blend);
        normalizeScale = one / sqrtf(weightStart * weightStart + weightEnd * weightEnd + 2.0f * weightStart * weightEnd * dot);
        weightStart *= normalizeScale;
        weightEnd *= normalizeScale;
    } else {
        weightStart = one - blend;
        weightEnd = blend;
    }
    result->x = startX * weightStart + endX * weightEnd;
    result->y = startY * weightStart + endY * weightEnd;
    result->z = startZ * weightStart + endZ * weightEnd;
    result->w = startW * weightStart + endW * weightEnd;
}
