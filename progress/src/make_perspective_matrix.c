f32 math_cos(f32);
f32 math_sin(f32);
void matrix_set_identity_f(f32 (*)[4]);
void convert_float_matrix_to_fixed(f32 (*)[4], void *);

/**
 * Builds a perspective projection matrix from fovy, aspect and near/far planes, uniformly scaled, and
 * writes it to outMatrix in fixed point. If perspNorm is non-NULL it stores a clamped normalisation
 * value derived from 1/(near+far). ROM float constants are kept as absolute addresses because their
 * pool mapping is required to match.
 */
void make_perspective_matrix(void *outMatrix, u16 *perspNorm, f32 fovy, f32 aspect, f32 nearZ, f32 farZ, f32 scale)
{
    f32 mf[4][4];
    f32 (*row)[4] = mf;
    f32 cot;
    s32 i;
    s32 j;

    matrix_set_identity_f(row);
    fovy *= *(f32 *)0x102470;
    fovy *= *(f32 *)0x102474;
    cot = math_cos(fovy) / math_sin(fovy);
    mf[0][0] = cot / aspect;
    mf[1][1] = cot;
    mf[2][2] = (nearZ + farZ) / (nearZ - farZ);
    mf[2][3] = *(f32 *)0x102478;
    mf[3][2] = (2.0f * nearZ * farZ) / (nearZ - farZ);
    mf[3][3] = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            (*row)[j] *= scale;
        }
        row++;
    }
    if (perspNorm != NULL) {
        if (nearZ + farZ <= *(f32 *)0x10247C) {
            *perspNorm = 0xFFFF;
        } else {
            f32 f = *(f32 *)0x102480 / (nearZ + farZ);
            f32 lim = *(f32 *)0x102484;
            u32 u;

            if (!(lim <= f)) {
                u = (s32) f;
            } else {
                u = (s32) (f - lim);
                u |= 0x80000000;
            }
            *perspNorm = u;
            if (*perspNorm <= 0) {
                *perspNorm = 1;
            }
        }
    }
    convert_float_matrix_to_fixed(mf, outMatrix);
}

