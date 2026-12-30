/**
 * Builds the shortest-arc quaternion (stored w,x,y,z) that rotates +Z onto
 * the given direction vector. Along-axis directions are special-cased;
 * the general case builds an unnormalised quaternion and scales it.
 */
void quaternion_shortest_arc_from_z(f32 *direction, f32 *quaternion) {
    f32 x, xSq, y, ySq, z, zSq, lengthSq, wComponent, xComponent;

    x = direction[0];
    xSq = x * x;
    y = direction[1];
    ySq = y * y;
    z = direction[2];
    zSq = z * z;
    lengthSq = xSq + ySq + zSq;

    if (zSq == lengthSq) {
        if (z < 0.0f) {
            quaternion[2] = *(f32 *)0x2026B8;
            quaternion[0] = 0.0f;
            quaternion[1] = 0.0f;
            quaternion[3] = 0.0f;
            return;
        }
        quaternion[1] = 0.0f;
        quaternion[0] = 1.0f;
        quaternion[2] = 0.0f;
        quaternion[3] = 0.0f;
        return;
    } else if (ySq == lengthSq) {
        wComponent = *(f32 *)0x2026C0;
        if (y < 0.0f) {
            xComponent = wComponent;
        } else {
            xComponent = -wComponent;
        }
        quaternion[0] = wComponent;
        quaternion[1] = xComponent;
        quaternion[2] = 0.0f;
        quaternion[3] = 0.0f;
    } else {
        f32 length, lengthPlusZ, xyProduct, xzSq, scaleK, yComponent, zComponent, normalizeScale;
        length = sqrtf(lengthSq);
        lengthPlusZ = length + z;
        xyProduct = x * y;
        xzSq = xSq + zSq;
        scaleK = sqrtf(xzSq) * lengthPlusZ + z * length + xzSq;
        wComponent = lengthPlusZ * scaleK;
        xComponent = -y * scaleK + xyProduct * x;
        yComponent = x * scaleK + xyProduct * y;
        zComponent = xyProduct * lengthPlusZ;
        normalizeScale = *(f32 *)0x2026C4 / (f32)sqrt((f64)(wComponent * wComponent + xComponent * xComponent + yComponent * yComponent + zComponent * zComponent));
        quaternion[0] = wComponent * normalizeScale;
        quaternion[1] = xComponent * normalizeScale;
        quaternion[2] = yComponent * normalizeScale;
        quaternion[3] = zComponent * normalizeScale;
    }
}
