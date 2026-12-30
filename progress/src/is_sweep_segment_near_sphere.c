typedef struct { s16 x, y, z; u16 radius; } SweepSphere;
extern f32 gSweepState[64];

/**
 * Tests a model's bounding sphere (s16 centre, u16 radius) against the
 * sweep segment prepared in gSweepState (endpoints at [0..2] and [3..5],
 * segment radius at [6], direction at [7..9], inverse length squared at
 * [24]). Returns 1 when the sphere comes within the combined radius of
 * either endpoint or of the closest point on the segment. The stack arrays
 * below are scratch the original compiler kept; the stores are retained.
 */
s32 is_sweep_segment_near_sphere(SweepSphere *sphere)
{
    f32 diffA[3];
    f32 closest[3];
    f32 sphereAndDiffB[7];
    f32 scratch[2];
    f32 diffClosestZ;
    f32 distA2;
    f32 distClosest2;
    f32 diffBy;
    f32 diffBx;
    f32 dot;
    f32 diffClosestY;
    f32 distB2;
    f32 diffAx;
    f32 dirY;
    f32 closestY;
    f32 t;
    f32 diffClosestY2;
    f32 diffBy2;
    f32 closestX;
    f32 diffAy;
    f32 dirZ;
    f32 closestZ;
    f32 radius;
    f32 diffClosestX;
    f32 x;
    f32 y;
    f32 radiusSum;
    f32 radiusSumSq;
    s32 result;
    f32 z;
    f32 *base;
    void *endpointBBase;
    void *dirBase;

    x = (f32)sphere->x;
    sphereAndDiffB[0] = x;
    y = (f32)sphere->y;
    base = gSweepState;
    sphereAndDiffB[1] = y;
    z = (f32)sphere->z;
    sphereAndDiffB[2] = z;
    radius = (f32)sphere->radius;
    radiusSum = radius + base[6];
    radiusSumSq = radiusSum;
    radiusSumSq *= radiusSum;
    {
        f32 *fenceBase;
        do
        {
            fenceBase = base;
        }
        while (0);
        diffBx = x - fenceBase[3];
    }
    endpointBBase = (void *) (base + 3);
    diffBy = y - (*((f32 *) (((char *) endpointBBase) + 4)));
    diffClosestZ = z - (*((f32 *) (((char *) endpointBBase) + 8)));
    sphereAndDiffB[3] = radius;
    sphereAndDiffB[4] = diffBx;
    distB2 = ((diffBx * diffBx) + (diffBy * diffBy)) + (diffClosestZ * diffClosestZ);
    sphereAndDiffB[5] = diffBy;
    sphereAndDiffB[6] = diffClosestZ;
    scratch[0] = distB2;
    if ((distB2 < radiusSumSq) || ((diffAx = x - base[0], diffAy = y - base[1], t = z - base[2], diffA[0] = diffAx, distA2 = ((diffAx * diffAx) + (diffAy * diffAy)) + (t * t), diffA[1] = diffAy, diffA[2] = t, scratch[0] = distA2, distA2 < radiusSumSq)))
    {
        return 1;
    }
    dirBase = (void *) (base + 7);
    dirY = *((f32 *) (((char *) dirBase) + 4));
    dirZ = *((f32 *) (((char *) dirBase) + 8));
    dot = ((diffAx * base[7]) + (diffAy * dirY)) + (t * dirZ);
    scratch[1] = dot;
    t = dot * base[24];
    scratch[1] = t;
    if ((t < 0.0f) || (((result = 0, !((*((f32 *) 0x202798)) < t))) && ((closestX = base[0] + (base[7] * t), diffClosestX = x - closestX, closestY = base[1] + (dirY * t), diffClosestY2 = y - closestY, closestZ = base[2] + (dirZ * t), diffClosestY = z - closestZ, result = 1, closest[0] = closestX, closest[1] = closestY, closest[2] = closestZ, sphereAndDiffB[4] = diffClosestX, distClosest2 = ((diffClosestX * diffClosestX) + (diffClosestY2 * diffClosestY2)) + (diffClosestY * diffClosestY), sphereAndDiffB[5] = diffClosestY2, sphereAndDiffB[6] = diffClosestY, scratch[0] = distClosest2, !(distClosest2 < radiusSumSq)))))
    {
        result = 0;
    }
    return result;
}
