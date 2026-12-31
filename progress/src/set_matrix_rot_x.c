extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern f32 gRotMatrix[];

/**
 * Writes the X-axis rotation submatrix into gRotMatrix: scales the angle by the ROM degrees-to-radians
 * float at 0x202494, then sets [4]=cos, [5]=-sin, [7]=sin, [8]=cos.
 */
void set_matrix_rot_x(f32 angleDegrees) {
    f32 angleRadians;
    f32 sinVal;
    f32 cosVal;

    angleRadians = angleDegrees * *(f32 *)0x202494;
    sinVal = math_sin(angleRadians);
    cosVal = math_cos(angleRadians);
    gRotMatrix[4] = cosVal;
    gRotMatrix[5] = -sinVal;
    gRotMatrix[7] = sinVal;
    gRotMatrix[8] = cosVal;
}

