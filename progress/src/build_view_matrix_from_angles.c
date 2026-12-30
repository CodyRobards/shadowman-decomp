f32 math_cos(f32);
f32 math_sin(f32);
typedef struct { u8 pad0[0xDC]; f32 mDC; u8 padE0[0x18]; f32 mF8; } S9D9C;
extern S9D9C *gView;
/**
 * Builds the 3x3 view rotation matrix from the camera's three angles in degrees: converts each angle
 * with the ROM degrees-to-radians constant, combines their sines/cosines headlessly into the nine
 * matrix elements, then scales the middle row by gView+0xDC and divides the last row by gView+0xF8
 * (the view's aspect/height fields in the local struct copy).
 */
void build_view_matrix_from_angles(f32 *arg0, f32 *arg1) {
    f32 angle0 = arg0[0];
    f32 k = *(f32 *)0x2024A8;
    f32 sin0 = math_sin(angle0 * k);
    f32 cos0 = math_cos(arg0[0] * k);
    f32 sin1 = math_sin(arg0[1] * k);
    f32 cos1 = math_cos(arg0[1] * k);
    f32 sin2 = math_sin(arg0[2] * k);
    f32 cos2 = math_cos(arg0[2] * k);
    f32 n = -cos0;
    f32 t1 = n * sin2;
    f32 t2 = cos0 * cos2;
    f32 t3 = n * sin1;
    f32 t4 = cos0 * cos1;
    f32 t5 = cos1 * cos2;
    f32 t6 = sin2 * cos1;
    f32 t7 = cos2 * sin1;
    f32 t8 = sin2 * sin1;
    f32 r8 = t6 * sin0 + t7;
    f32 r12 = t7 * sin0 + t6;
    f32 r14 = t8 - t5 * sin0;
    f32 r0 = t5 - t8 * sin0;
    arg1[7] = sin0;
    arg1[1] = t1;
    arg1[4] = t2;
    arg1[6] = t3;
    arg1[8] = t4;
    arg1[2] = r8;
    arg1[3] = r12;
    arg1[5] = r14;
    arg1[0] = r0;
    arg1[6] /= gView->mF8;
    arg1[7] /= gView->mF8;
    arg1[8] /= gView->mF8;
    arg1[3] *= gView->mDC;
    arg1[4] *= gView->mDC;
    arg1[5] *= gView->mDC;
}

