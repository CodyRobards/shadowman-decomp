#include "common.h"

void func_8011360C(f32 *);
void func_8011365C(f32 *, void *);
void func_80113B00(void *m, f32 x, f32 y, f32 z)
{
    f32 mf[4][4];
    f32 *p = &mf[0][0];
    func_8011360C(p);
    mf[0][0] = x;
    mf[1][1] = y;
    mf[2][2] = z;
    mf[3][3] = 1.0f;
    func_8011365C(p, m);
}
