extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern f32 gRotMatrix[];

void set_matrix_rot_x(f32 arg0) {
    f32 a;
    f32 s;
    f32 c;

    a = arg0 * *(f32 *)0x202494;
    s = math_sin(a);
    c = math_cos(a);
    gRotMatrix[4] = c;
    gRotMatrix[5] = -s;
    gRotMatrix[7] = s;
    gRotMatrix[8] = c;
}

