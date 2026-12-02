s32 func_80113AD0();
s32 func_8023A0DC();
f32 func_802759C4(f32, void *);
s32 func_802A5EC4();
extern s32 D_217A6C;
extern void *D_8006A4FC;
extern s32 D_80075568;
extern void *D_8007AFF8;
inline static int inline_fn(s32 arg0)
{
  return arg0 + 1;
}

void func_8028F8E0(s32 arg0, s32 arg1)
{
  f32 sp18[3];
  f32 sp28[3];
  f32 temp_fa0;
  f32 temp_fs0;
  f32 temp_fs0_2;
  f32 temp_fs0f;
  f32 temp_fv1;
  s32 temp_v1;
  u32 sixty = 60;
  f32 temp;
  func_8023A0DC(0, 0, 0x42B40000, sp18, ((u8 *) D_8006A4FC) + 0x34);
  temp_fs0f = *((f32 *) 0x215604);
  sp18[0] += *((f32 *) (((s8 *) D_8006A4FC) + 0x24));
  sp18[1] += (*((f32 *) (((s8 *) D_8006A4FC) + 0x28))) + temp_fs0f;
  sp18[2] += *((f32 *) (((s8 *) D_8006A4FC) + 0x2C));
  temp_fs0 = (f32) inline_fn(func_80113AD0() % sixty);
  temp_v1 = func_80113AD0() % sixty;
  temp_fv1 = *((f32 *) 0x215608);
  temp_fs0_2 = temp_fs0 - temp_fv1;
  temp = *((f32 *) (((s8 *) D_80075568) + 0x24));
  sp28[0] = (temp - (*((f32 *) (((s8 *) D_8006A4FC) + 0x24)))) + temp_fs0_2;
  temp_fa0 = (((*((f32 *) (((s8 *) D_80075568) + 0x28))) - (*((f32 *) (((s8 *) D_8006A4FC) + 0x28)))) - temp_fs0f) + (((f32) inline_fn(temp_v1)) - temp_fv1);
  sp28[1] = temp_fa0;
  sp28[2] = ((*((f32 *) (((s8 *) D_80075568) + 0x2C))) - (*((f32 *) (((s8 *) D_8006A4FC) + 0x2C)))) - temp_fs0_2;
  sp28[1] = func_802759C4(temp_fa0, D_8006A4FC);
  func_802A5EC4(sp18, sp28, &D_217A6C, 0, 1, (s32) (*((u8 *) (((s8 *) D_8007AFF8) + 0x40))));
}

