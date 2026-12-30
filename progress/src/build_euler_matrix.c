f32 math_cos(f32);
f32 math_sin(f32);

/**
 * Builds a 3x3 rotation matrix from the three Euler angles in eulerAngles using their sine/cosine
 * products.
 */
void build_euler_matrix(f32 *eulerAngles, f32 (*matrix)[3])
{
    f32 sx, cx, sy, cy, sz, cz;
    f32 sycz, cycz, sysz, cysz;

    sx = math_sin(eulerAngles[0]);
    cx = math_cos(eulerAngles[0]);
    sy = math_sin(eulerAngles[1]);
    cy = math_cos(eulerAngles[1]);
    sz = math_sin(eulerAngles[2]);
    cz = math_cos(eulerAngles[2]);

    sycz = sy * cz;
    cycz = cy * cz;
    sysz = sy * sz;
    cysz = cy * sz;

    matrix[0][0] = cycz + sx * sysz;
    matrix[0][1] = sx * sycz - cysz;
    matrix[0][2] = cx * sy;
    matrix[1][0] = cx * sz;
    matrix[1][1] = cx * cz;
    matrix[1][2] = -sx;
    matrix[2][0] = sx * cysz - sycz;
    matrix[2][1] = sysz + sx * cycz;
    matrix[2][2] = cx * cy;
}
