void matrix_set_identity_f(f32 *);
void convert_float_matrix_to_fixed(f32 *, void *);
/**
 * Builds a diagonal scale matrix with scaleX, scaleY and scaleZ on the diagonal (1.0 in the corner)
 * and converts it to the fixed-point Mtx format the RSP expects. Caller init_face_chain_and_scale_matrix uses it to
 * initialise a global scope/view matrix.
 */
void make_diagonal_scale_fixed_matrix(void *fixedMatrix, f32 scaleX, f32 scaleY, f32 scaleZ)
{
    f32 floatMatrix[4][4];
    f32 *floatBase = &floatMatrix[0][0];
    matrix_set_identity_f(floatBase);
    floatMatrix[0][0] = scaleX;
    floatMatrix[1][1] = scaleY;
    floatMatrix[2][2] = scaleZ;
    floatMatrix[3][3] = 1.0f;
    convert_float_matrix_to_fixed(floatBase, fixedMatrix);
}
