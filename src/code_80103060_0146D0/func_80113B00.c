#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
typedef struct { f32 m[4][4]; } Mat;
void func_8011360C(Mat *); s32 func_8011365C(Mat *, s32);
void func_80113B00(s32 out, f32 x, f32 y, f32 z) {
 Mat a; Mat *p = &a;
 func_8011360C(p);
 a.m[0][0]=x; a.m[1][1]=y; a.m[2][2]=z; a.m[3][3]=*(const f32 *)0x1024A0;
 func_8011365C(p,out);
}
