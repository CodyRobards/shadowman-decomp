f32 math_cos(f32);
f32 math_sin(f32);
/**
 * Builds a 3x3 rotation matrix (nine floats) from three Euler angles in degrees; converts each angle
 * to radians, then fills the matrix rows/columns from their sines and cosines for the caller to apply
 * to an object.
 */
void angles_to_matrix(f32 *anglesDegrees, f32 *matrix) {
    f32 firstAngleCached = anglesDegrees[0];
    f32 degToRad = *(f32 *)0x2024A0;
    f32 sinX = math_sin(firstAngleCached * degToRad);
    f32 cosX = math_cos(anglesDegrees[0] * degToRad);
    f32 sinY = math_sin(anglesDegrees[1] * degToRad);
    f32 cosY = math_cos(anglesDegrees[1] * degToRad);
    f32 sinZ = math_sin(anglesDegrees[2] * degToRad);
    f32 cosZ = math_cos(anglesDegrees[2] * degToRad);
    f32 negCosX = -cosX;
    f32 negCosXsinZ = negCosX * sinZ;
    f32 cosXcosZ = cosX * cosZ;
    f32 negCosXsinY = negCosX * sinY;
    f32 cosXcosY = cosX * cosY;
    f32 cosYcosZ = cosY * cosZ;
    f32 sinZcosY = sinZ * cosY;
    f32 cosZsinY = cosZ * sinY;
    f32 sinZsinY = sinZ * sinY;
    f32 matrix21 = sinZcosY * sinX + cosZsinY;
    f32 matrix12 = cosZsinY * sinX + sinZcosY;
    f32 matrix22 = sinZsinY - cosYcosZ * sinX;
    f32 matrix00 = cosYcosZ - sinZsinY * sinX;
    matrix[7] = sinX;
    matrix[1] = negCosXsinZ;
    matrix[4] = cosXcosZ;
    matrix[6] = negCosXsinY;
    matrix[8] = cosXcosY;
    matrix[2] = matrix21;
    matrix[3] = matrix12;
    matrix[5] = matrix22;
    matrix[0] = matrix00;
}
