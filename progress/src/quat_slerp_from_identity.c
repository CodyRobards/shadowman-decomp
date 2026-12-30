f32 compute_slerp_sin_weight(f32, f32);

/**
 * Slerps between the identity quaternion and quat by fraction: the result
 * is identityWeight * identity + quatWeight * quat, a fractional rotation
 * along quat's axis. fraction <= 0 writes the identity quaternion and
 * fraction >= 1 copies quat. Near-identity quaternions (1 - scalar^2 at or
 * below the epsilon constant) fall back to linear weights; otherwise the
 * weights come from the sin(fraction * theta) polynomial in compute_slerp_sin_weight
 * and are normalised. The skeleton evaluator calls this per animation
 * frame to bake frame rotations from a keyframed quaternion.
 */
void quat_slerp_from_identity(f32 *quat, f32 *result, f32 fraction)
{
    f32 scalar;
    f32 vecX;
    f32 vecY;
    f32 vecZ;
    f32 one;
    f32 sinSquared;
    f32 quatWeight;
    f32 identityWeight;
    f32 normalizer;

    if (fraction <= 0.0f) {
        result[0] = *(f32 *)0x2026A8;
        result[1] = 0.0f;
        result[2] = 0.0f;
        result[3] = 0.0f;
        return;
    }
    one = *(f32 *)0x2026AC;
    if (fraction >= one) {
        result[0] = quat[0];
        result[1] = quat[1];
        result[2] = quat[2];
        result[3] = quat[3];
        return;
    }
    scalar = quat[0];
    do {
        vecX = quat[1];
        vecY = quat[2];
        vecZ = quat[3];
    } while (0);
    if (scalar < 0.0f) {
        scalar = -scalar;
        do {
            vecX = -vecX;
            vecY = -vecY;
            vecZ = -vecZ;
        } while (0);
    }
    sinSquared = one - scalar * scalar;
    if (sinSquared > *(f32 *)0x2026B0) {
        quatWeight = compute_slerp_sin_weight(sinSquared, fraction);
        identityWeight = compute_slerp_sin_weight(sinSquared, one - fraction);
        normalizer = one / sqrtf(identityWeight * identityWeight + quatWeight * quatWeight + 2.0f * identityWeight * quatWeight * scalar);
        identityWeight *= normalizer;
        quatWeight *= normalizer;
    } else {
        identityWeight = one - fraction;
        quatWeight = fraction;
    }
    result[0] = scalar * quatWeight + identityWeight;
    result[1] = vecX * quatWeight;
    result[2] = vecY * quatWeight;
    result[3] = vecZ * quatWeight;
}
