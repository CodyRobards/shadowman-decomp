s32 func_8023A0DC(s32, void *, s32 *, void *);
s32 func_8026FCC4(f32, f32, f32, f32, f32, f32, f32);
s32 func_80270090(s32, void *);
f32 func_80271DBC();
extern void *D_8006A4FC;
extern s32 D_8007AFC0;
extern s32 D_8007AFD0;
extern void *D_8007AFF8;
f32 func_80271C9C(f32 arg1, s32 arg2, s32 arg3)
{
  f32 ret;
  f32 temp_fs0;
  f32 temp_fv0;
  temp_fv0 = *((f32 *) 0x213FCC); temp_fs0 = *((f32 *) (((char *) D_8007AFF8) + 0x6C));
  if (temp_fs0 == temp_fv0)
  {
    s32 *__base_D_8007AFC0 = &D_8007AFC0;
    do { do
    {
      *((f32 *) (((char *) __base_D_8007AFC0) + 0)) = *((f32 *) (((char *) D_8006A4FC) + 0x24));
      *((f32 *) (((char *) __base_D_8007AFC0) + 4)) = (*((f32 *) (((char *) D_8006A4FC) + 0x28))) + arg1;
      *((f32 *) (((char *) __base_D_8007AFC0) + 8)) = *((f32 *) (((char *) D_8006A4FC) + 0x2C));
      func_8023A0DC(0, D_8007AFF8, &D_8007AFD0, D_8006A4FC + 0x34);
      *((f32 *) (((char *) (&D_8007AFD0)) + 0)) = (*((f32 *) (((char *) __base_D_8007AFC0) + 0))) + (*((f32 *) (((char *) (&D_8007AFD0)) + 0)));
      *((f32 *) (((char *) (&D_8007AFD0)) + 4)) = (*((f32 *) (((char *) __base_D_8007AFC0) + 4))) + (*((f32 *) (((char *) (&D_8007AFD0)) + 4)));
      *((f32 *) (((char *) (&D_8007AFD0)) + 8)) = (*((f32 *) (((char *) __base_D_8007AFC0) + 8))) + (*((f32 *) (((char *) (&D_8007AFD0)) + 8)));
    }
    while (0);
    if (((unsigned long) __base_D_8007AFC0) & 0x100)
    {
      func_8026FCC4(*((f32 *) (((char *) __base_D_8007AFC0) + 0)), *((f32 *) (((char *) __base_D_8007AFC0) + 4)), *((f32 *) (((char *) __base_D_8007AFC0) + 8)), *((f32 *) (((char *) (&D_8007AFD0)) + 0)), *((f32 *) (((char *) (&D_8007AFD0)) + 4)), *((f32 *) (((char *) (&D_8007AFD0)) + 8)), *((f32 *) 0x213FD0));
    }
    else
    {
      func_8026FCC4(*((f32 *) (((char *) __base_D_8007AFC0) + 0)), *((f32 *) (((char *) __base_D_8007AFC0) + 4)), *((f32 *) (((char *) __base_D_8007AFC0) + 8)), *((f32 *) (((char *) (&D_8007AFD0)) + 0)), *((f32 *) (((char *) (&D_8007AFD0)) + 4)), *((f32 *) (((char *) (&D_8007AFD0)) + 8)), *((f32 *) 0x213FD0));
    }
    ret = func_80271DBC(); } while (0);
  }
  else
  {
    *((f32 *) (((char *) D_8007AFF8) + 0x6C)) = temp_fv0;
    *((s32 *) (((char *) D_8007AFF8) + 0x44)) &= ~0x400;
    func_80270090(arg3 & 0xFF, D_8007AFF8);
    ret = temp_fs0;
  }
  return ret;
}

