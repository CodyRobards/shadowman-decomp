typedef struct { f32 x, y, z; } BsplinePoint;
f32 bspline_basis_function(s32, s32, s32, f32);

/**
 * Samples a 3D B-spline curve into samples[]: for each of the first sampleCount-1 outputs it blends
 * controlPoints[0..lastControlPoint] with bspline_basis_function weights at evenly spaced curve
 * parameters, then sets the last sample directly to controlPoints[lastControlPoint]. Used by the
 * particle-effect code to build a wavy path (order 4, 12 samples).
 */
void evaluate_bspline_curve(BsplinePoint *controlPoints, s32 lastControlPoint, s32 knotsBase, s32 order, BsplinePoint *samples, s32 sampleCount) {
    f32 curveT;
    f32 tStep;
    f32 weight;
    s32 sampleIndex;
    s32 controlIndex;

    curveT = 0.0f;
    tStep = (f32)(lastControlPoint - order + 2) / (f32)(sampleCount - 1);
    for (sampleIndex = 0; sampleIndex < sampleCount - 1; sampleIndex++) {
        samples[sampleIndex].x = samples[sampleIndex].y = samples[sampleIndex].z = 0.0f;
        for (controlIndex = 0; controlIndex <= lastControlPoint; controlIndex++) {
            weight = bspline_basis_function(controlIndex, order, knotsBase, curveT);
            samples[sampleIndex].x += controlPoints[controlIndex].x * weight;
            samples[sampleIndex].y += controlPoints[controlIndex].y * weight;
            samples[sampleIndex].z += controlPoints[controlIndex].z * weight;
        }
        curveT += tStep;
    }
    samples[sampleCount - 1] = controlPoints[lastControlPoint];
}
