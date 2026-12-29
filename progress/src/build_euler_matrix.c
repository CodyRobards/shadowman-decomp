f32 math_cos(f32);
f32 math_sin(f32);
void build_euler_matrix(f32 *arg0, f32 (*mf)[3])
{
    f32 sx, cx, sy, cy, sz, cz;
    f32 sycz, cycz, sysz, cysz;

    sx = math_sin(arg0[0]);
    cx = math_cos(arg0[0]);
    sy = math_sin(arg0[1]);
    cy = math_cos(arg0[1]);
    sz = math_sin(arg0[2]);
    cz = math_cos(arg0[2]);

    sycz = sy * cz;
    cycz = cy * cz;
    sysz = sy * sz;
    cysz = cy * sz;

    mf[0][0] = cycz + sx * sysz;
    mf[0][1] = sx * sycz - cysz;
    mf[0][2] = cx * sy;
    mf[1][0] = cx * sz;
    mf[1][1] = cx * cz;
    mf[1][2] = -sx;
    mf[2][0] = sx * cysz - sycz;
    mf[2][1] = sysz + sx * cycz;
    mf[2][2] = cx * cy;
}

