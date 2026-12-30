f32 math_cos(f32);
f32 math_sin(f32);

/**
 * Builds a 3x4 rotation-plus-translation matrix from the pitch and yaw
 * angles (anglesDeg[0], anglesDeg[1], in degrees) and a position.
 * The 3x3 part combines sin/cos of pitch and yaw (no roll) and the
 * last row copies the position. Called by the oscillating, swinging
 * and triggered object updates to orient their models.
 */
void build_matrix(f32 *anglesDeg, f32 *outMatrix, f32 *position) {
    f32 degToRad;
    f32 pitchDeg, yawDeg;
    f32 pitchRad, yawRad, sinPitch, cosPitch, sinYaw, cosYaw;

    pitchDeg = anglesDeg[0];
    degToRad = *(f32 *)0x2024CC;
    pitchRad = pitchDeg * degToRad;
    yawDeg = anglesDeg[1];
    yawRad = yawDeg * degToRad;
    sinPitch = math_sin(pitchRad);
    cosPitch = math_cos(pitchRad);
    sinYaw = math_sin(yawRad);
    cosYaw = math_cos(yawRad);
    outMatrix[4] = cosPitch;
    outMatrix[0] = cosYaw;
    *(s32 *)&outMatrix[1] = 0;
    outMatrix[2] = sinYaw;
    outMatrix[7] = sinPitch;
    outMatrix[3] = sinPitch * sinYaw;
    outMatrix[5] = -sinPitch * cosYaw;
    outMatrix[6] = -cosPitch * sinYaw;
    outMatrix[8] = cosPitch * cosYaw;
    outMatrix[9] = position[0];
    outMatrix[10] = position[1];
    outMatrix[11] = position[2];
}
