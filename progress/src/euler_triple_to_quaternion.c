/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

f32 math_cos(f32);
f32 math_sin(f32);
s32 quat_multiply();
s32 quat_normalize();

/**
 * Builds the quaternion for Euler angles eulerAngles[0..2] in degrees: scales each by the ROM
 * degrees-to-radians constant, forms the three single-axis (cos,sin) quaternions, normalizes each,
 * multiplies quatY * quatX into out, then normalizes out. Used by evaluate_animation_joint to turn
 * Blend.euler2 into a blend quaternion.
 */
void euler_triple_to_quaternion(f32 *out, void *eulerAngles) {
    f32 quatZ[4];
    f32 quatX[4];
    f32 quatY[4];
    register f32 degreesToRadians;

    {
        f32 firstAngle = *(f32 *)((char *)(eulerAngles) + 0);
        degreesToRadians = *(f32 *)0x202634;
        quatX[0] = math_cos(firstAngle * degreesToRadians);
    }
    quatX[1] = math_sin((*(f32 *)((char *)(eulerAngles) + 0)) * degreesToRadians);
    quatX[2] = 0;
    quatX[3] = 0;
    quatY[0] = math_cos((*(f32 *)((char *)(eulerAngles) + 4)) * degreesToRadians);
    quatY[1] = 0;
    quatY[2] = math_sin((*(f32 *)((char *)(eulerAngles) + 4)) * degreesToRadians);
    quatY[3] = 0;
    quatZ[0] = math_cos((*(f32 *)((char *)(eulerAngles) + 8)) * degreesToRadians);
    quatZ[1] = 0;
    quatZ[2] = 0;
    quatZ[3] = math_sin((*(f32 *)((char *)(eulerAngles) + 8)) * degreesToRadians);
    quat_normalize(quatX);
    quat_normalize(quatZ);
    quat_normalize(quatY);
    quat_multiply(quatY, quatX, out);
    quat_normalize(out);
}

