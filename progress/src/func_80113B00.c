void func_8011360C(f32 *);
void convert_float_matrix_to_fixed(f32 *, void *);
void func_80113B00(void *m, f32 x, f32 y, f32 z)
{
    f32 mf[4][4];
    f32 *p = &mf[0][0];
    func_8011360C(p);
    mf[0][0] = x;
    mf[1][1] = y;
    mf[2][2] = z;
    mf[3][3] = 1.0f;
    convert_float_matrix_to_fixed(p, m);
}
