extern f32 func_801132A0(f32);
extern f32 func_80113BE0(f32);
extern f32 gRotMatrix[];

void set_matrix_rot_x(f32 arg0) {
    f32 a;
    f32 s;
    f32 c;

    a = arg0 * *(f32 *)0x202494;
    s = func_80113BE0(a);
    c = func_801132A0(a);
    gRotMatrix[4] = c;
    gRotMatrix[5] = -s;
    gRotMatrix[7] = s;
    gRotMatrix[8] = c;
}

