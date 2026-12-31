s32 func_80241114();
s32 sphere_hits_tri();

/**
 * Broad-phase sphere-vs-face test for the contact sweep: if the sphere centre is farther from the
 * face's bounding-sphere centre (the s16 triple at face+0xA) than the sum of the probe radius and the
 * face's bounding radius (u16 at face+0x10), the face cannot be touched and it returns 0; otherwise it
 * defers to the exact edge-slab test in sphere_hits_tri. Called by sweep_sphere_contacts and
 * sweep_test_start with the swept sphere's centre and radius.
 */
s32 sphere_hits_face(u8 *face, f32 *sphereCentre, f32 radius) {
    f32 centreOffset[3];
    f32 distanceSq[2];
    f32 combinedRadiusSq;
    s16 *faceCentre;

    combinedRadiusSq = (f32)*(u16 *)(face + 0x10) + radius;
    combinedRadiusSq = combinedRadiusSq * combinedRadiusSq;
    faceCentre = (s16 *)(face + 0xA);
    centreOffset[0] = (f32)faceCentre[0] - sphereCentre[0];
    centreOffset[1] = (f32)faceCentre[1] - sphereCentre[1];
    centreOffset[2] = (f32)faceCentre[2] - sphereCentre[2];
    distanceSq[0] = centreOffset[0] * centreOffset[0] + centreOffset[1] * centreOffset[1] + centreOffset[2] * centreOffset[2];
    if (combinedRadiusSq < distanceSq[0]) {
        return 0;
    }
    return sphere_hits_tri(face, sphereCentre);
}

