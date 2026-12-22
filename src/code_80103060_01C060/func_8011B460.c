#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
typedef struct 
{
  s32 f0;
  s32 f4;
  void *f8;
  s32 fC;
  s32 f10;
  s32 *volatile f14;
} CtrlBlk;
extern CtrlBlk D_800512D8;
extern s16 D_80028828;
extern s16 D_8002882A;
extern s16 D_8002882C;
extern s16 D_8002882E;
extern s16 D_80028830;
u64 func_8011D5C0(s64, s64);

u32 func_8011B460(s32 *arg0, s32 arg1, s32 *arg2)
{
    s32 first, second, third;
    s64 scaled;
    s32 temp;
    s64 temp2;
    CtrlBlk *p = &D_800512D8;
    p->f8 = arg0;
    p->f14 = arg0;
    temp = arg0[0];
    first = temp;
    p->f14 = arg0 + 1;
    *(volatile s32 *)(void *)p = first;
    p->f10 = *(volatile s32 *)&arg0[1];
    second = *(volatile s32 *)&arg0[1];
    p->f14 = arg0 + 2;
    p->fC = second;
    third = *(volatile s32 *)&arg0[2];
    arg0 += 3;
    temp2 = (s64)(u32)arg1;
    p->f14 = arg0;
    *(s16 *)0x8002882E = 0;
    *(s16 *)0x80028830 = 0;
    *(s16 *)0x80028828 = 0;
    *(s16 *)0x8002882A = 0;
    *(s16 *)0x8002882C = 0;
    p->f4 = third;
    *arg2 = first;
    third = p->f10;
    scaled = (s64)third * 0x0F424000;
    return (u32)(scaled / temp2);
}
