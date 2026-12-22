#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
s32 func_80232B4C(void *);
s32 func_80236A18(s32 *, void *, f32 *);
s32 func_80240418(s32 *, void *, f32, s32);
extern s32 D_212078;
extern f32 D_80044E9C;
extern s32 D_8004588C;
extern void *D_8005EA2C;
extern s32 D_800752D0;
extern u16 D_80075534;
extern s32 D_80075568;
extern f32 D_80075580;
extern s32 D_8007558C;
extern s32 D_800755F8;
extern void *D_8007BDE8[];
extern s32 D_8007BDFC;
extern s32 D_8007BE18;
extern f32 D_8007BE74;
extern f32 D_8007BEB4;
void func_802C1EB4(void *arg0, void *arg1)
{
  s32 *__base_D_80075568;
  s32 *__base_D_212078;
  f32 __repair_pin_0;
  f32 sp10[2];
  f32 temp_fv0;
  f32 edge;
  f32 temp_fv0_2;
  f32 temp_fv0_3;
  f32 temp_fv0_4;
  f32 temp_fv0_5;
  f32 temp_fv0_6;
  f32 temp_fv0_7;
  f32 temp_fv0f;
  f32 temp_fv0f_2;
  f32 temp_fv0f_3;
  f32 temp_fv1f;
  f32 temp_fv1f_2;
  volatile int pad;
  f32 var_fs0;
  f32 var_fs0f;
  f32 var_fs1;
  f32 var_fv0;
  f32 var_fv0_2;
  f32 var_fv0_3;
  f32 var_fv0f;
  s32 temp_a0;
  s32 var_v0;
  void *temp_a0_2;
  void *temp_v1;
  temp_a0 = *((s32 *) (((s8 *) arg0) - (-0x18)));
  if (temp_a0 == 1)
  {
    temp_a0_2 = *((void **) (((s8 *) arg1) + 0x6C));
    if ((((*((u8 *) (((s8 *) temp_a0_2) + 0x3B))) != 0) || (D_8004588C == 2)) && ((*((s32 *) (((s8 *) temp_a0_2) + 0x44))) & 0x08000000))
    {
      __base_D_212078 = &D_212078;
      var_fs1 = (f32) (*((s8 *) (((s8 *) (((s8 *) __base_D_212078) + ((*((u8 *) (((s8 *) temp_a0_2) + 0x40))) * 0x6C))) + 0xA)));
      if (var_fs1 == 0.0f)
      {
        var_fs1 = *((f32 *) 0x2182A4);
      }
      var_fs0f = *((f32 *) (((s8 *) temp_a0_2) + 0x80));
      if ((var_fs0f != (*((f32 *) 0x2182A8))) && (!(D_8007BEB4 < var_fs0f)))
      {
        sp10[1] = *((f32 *) (((s8 *) temp_a0_2) + 0x84));
        if (var_fs0f != 0.0f)
        {
          temp_fv0 = *((f32 *) (((s8 *) (((s8 *) __base_D_212078) + ((*((u8 *) (((s8 *) temp_a0_2) + 0x40))) * 0x6C))) + 0x10));
          if (var_fs0f < (temp_fv0 * temp_fv0))
          {
            *((s32 *) (((s8 *) temp_a0_2) + 0x44)) = (s32) ((*((s32 *) (((s8 *) temp_a0_2) + 0x44))) | 0x800000);
          }
        }
        goto block_19;
      }
    }
  }
  else
    if (temp_a0 == 2)
  {
    temp_v1 = *((void **) (((s8 *) arg0) + 0xC));
    if (D_8004588C == temp_a0)
    {
      if ((*((s32 *) (((s8 *) temp_v1) + 0x20))) == 0)
      {
        var_v0 = *((s32 *) (((s8 *) temp_v1) + 0x24));
        goto block_16;
      }
      goto block_17;
    }
    var_v0 = *((s32 *) (((s8 *) temp_v1) + 0x20));
    block_16:
    if (var_v0 != 0)
    {
      block_17:
      __base_D_80075568 = &D_80075568;
      temp_fv1f = (*((f32 *) (((s8 *) __base_D_80075568) + 0x28))) - (*((f32 *) (((s8 *) arg1) + 4)));

      temp_fv0f = (*((f32 *) (((s8 *) __base_D_80075568) + 0x24))) - (*((f32 *) (((s8 *) arg1) + 0)));
      temp_fv0_2 = (*((f32 *) (((s8 *) __base_D_80075568) + 0x2C))) - (*((f32 *) (((s8 *) arg1) + 8)));
      var_fs0f = ((temp_fv0f * temp_fv0f) + (temp_fv1f * temp_fv1f)) + (temp_fv0_2 * temp_fv0_2);
      if (!(D_8007BEB4 < var_fs0f))
      {
        var_fs1 = *((f32 *) 0x2182AC);
        block_19:
        func_80236A18(&D_8007558C, arg1, sp10);

        var_fs0 = sp10[1] - (*((f32 *) (((s8 *) (&D_8007558C)) + (-8))));
        {
          f32 zero = 0.0f;
          if (var_fs0 < zero)
          {
            edge = *((f32 *) 0x2182B0);
            do {
              var_fs0 += edge;
            } while (var_fs0 < zero);
          }
        }
        temp_fv0_3 = *((f32 *) 0x2182B4);
        if (temp_fv0_3 < var_fs0)
        {
          do
          {
            var_fs0 -= temp_fv0_3;
          }
          while (temp_fv0_3 < var_fs0);
        }
        edge = D_80044E9C;
        temp_fv1f_2 = *((f32 *) 0x2182B8);
        if (((temp_fv1f_2 - edge) < var_fs0) || (var_fs0 < edge))
        {
          if (D_800752D0 == 0)
          {
            temp_fv0_4 = sp10[0] + D_80075580;
            sp10[0] = temp_fv0_4;
            if (temp_fv0_4 < 0.0f)
            {
              __repair_pin_0 = temp_fv1f_2;
              do
              {
                temp_fv0_5 = sp10[0] + __repair_pin_0;
                sp10[0] = temp_fv0_5;
              }
              while (temp_fv0_5 < 0.0f);
            }
            var_fv0 = sp10[0];
            temp_fv0f_2 = *((f32 *) 0x2182BC);
            if (temp_fv0f_2 < var_fv0)
            {
              do
              {
                var_fv0 -= temp_fv0f_2;
                sp10[0] = var_fv0;
              }
              while (temp_fv0f_2 < var_fv0);
            }
            if ((D_800755F8 != 0) && (D_80075534 & 0x100))
            {
              temp_fv0_6 = sp10[0] - (*((f32 *) 0x2182C0));
              sp10[0] = temp_fv0_6;
              if (temp_fv0_6 < 0.0f)
              {
                __repair_pin_0 = *((f32 *) 0x2182C4);
                do
                {
                  temp_fv0_7 = sp10[0] + __repair_pin_0;
                  sp10[0] = temp_fv0_7;
                }
                while (temp_fv0_7 < 0.0f);
              }
              var_fv0_2 = sp10[0];
              temp_fv0f_3 = *((f32 *) 0x2182C8);
              if (temp_fv0f_3 < var_fv0_2)
              {
                do
                {
                  var_fv0_2 -= temp_fv0f_3;
                  sp10[0] = var_fv0_2;
                }
                while (temp_fv0f_3 < var_fv0_2);
              }
              var_fv0f = sp10[0];
              if (!((*((f32 *) 0x2182CC)) < var_fv0f))
              {
                var_fv0_3 = *((f32 *) 0x2182D0);
                goto block_51;
              }
              goto block_52;
            }
            var_fv0f = sp10[0];
            if (!((*((f32 *) 0x2182D4)) < var_fv0f))
            {
              var_fv0_3 = *((f32 *) 0x2182D8);
              goto block_51;
            }
            goto block_52;
          }
          var_fv0f = sp10[0] + (*((f32 *) (((s8 *) D_8005EA2C) + 0x18)));
          {
            f32 ea_step;
            f32 dc_step;
            if (var_fv0f < 0.0f)
            {
              ea_step = temp_fv1f_2;
              do
              {
                var_fv0f += ea_step;
              }
              while (var_fv0f < (__repair_pin_0 = 0.0f));
            }
            dc_step = *((f32 *) 0x2182DC);
            if (dc_step < var_fv0f)
            {
              do
              {
                var_fv0f -= dc_step;
              }
              while (dc_step < var_fv0f);
            }
          }
          if (!((*((f32 *) 0x2182E0)) < var_fv0f))
          {
            var_fv0_3 = *((f32 *) 0x2182E4);
            block_51:
            if (var_fv0f < var_fv0_3)
            {
              goto block_52;
            }

          }
          else
          {
            block_52:
            if ((var_fs0f != 0.0f) && (func_80232B4C(arg1) != 0))
            {
              if ((*((f32 *) 0x2182E8)) < var_fs0)
              {
                var_fs0 -= *((f32 *) 0x2182EC);
              }
              var_fs0 = fabsf(var_fs0);
              edge = fabsf((D_80044E9C - var_fs0) / D_80044E9C) + (*((f32 *) 0x2182F0));
              temp_fv0_3 = edge * *((f32 *) 0x2182F4);
              __repair_pin_0 = var_fs1 * temp_fv0_3;
              var_fs0f = *((f32 *) 0x2182F8) - var_fs0f / D_8007BEB4;
              var_fs0f *= __repair_pin_0;
              if ((arg1 == D_8007BDE8[0]) || (arg1 == D_8007BDE8[1]))
              {
                var_fs0f *= *((f32 *) 0x2182FC);
              }
              if (D_8007BE74 < var_fs0f)
              {
                if ((*((s32 *) (((u8 *) arg0) + 0x18))) == 1)
                {
                  if (D_8004588C != 2)
                  {
                    D_8007BDFC++;
                  }
                  else
                  {
                    D_8007BE18++;
                  }
                  if (func_80240418(&D_8007558C, arg1, 1.0f, 1) == 0)
                  {
                    D_8007BE74 = var_fs0f;
                    D_8007BDE8[D_8004588C] = arg1;
                  }
                }
                else
                {
                  D_8007BDFC++;
                  if (func_80240418(&D_8007558C, arg1, 1.0f, 1) == 0)
                  {
                    D_8007BE74 = var_fs0f;
                    D_8007BDE8[D_8004588C] = arg1;
                  }
                }
              }
            }

          }
        }
      }
    }

  }
}



