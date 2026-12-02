s32 func_8023DF7C(s32 *, s32 *, s32, s32, s32, s32);
s32 func_802403D4(f32 *, f32 *, f32);
f32 func_802C880C(s32);
extern s32 D_8002DBD0;
extern s32 D_80044EB0;
extern s32 D_80061A10;
extern s32 D_8006A510;
extern s32 D_8006A5B4;
extern s32 D_80075518;
extern s16 D_8007553A;
extern s32 D_80075568;
inline static char *inline_fn(s32 *arg0)
{
  return (char *) arg0;
}

void func_802BBAEC(void)
{
  s32 *__base_D_8006A510;
  s32 *__base_D_80044EB0;
  s32 *__base_D_8002DBD0;
  f32 sp18;
  f32 sp1C;
  f32 sp20;
  f32 sp28[3];
  s32 var_a2;
  f32 temp_fs0;
  f32 temp_ft1;
  f32 temp_ft1f;
  f32 temp_fv0;
  f32 temp_fv0f;
  f32 temp_fv1;
  f32 temp_fv1_2;
  f32 temp_fv1f;
  void *temp_v0;
  __base_D_80044EB0 = &D_80044EB0;
  __base_D_8002DBD0 = &D_8002DBD0;
  {
    if ((((*((s32 *) (inline_fn(__base_D_80044EB0) + 0xB0))) != 0) && ((*((s16 *) (inline_fn(__base_D_80044EB0) + 0xC6))) != 0)) && (((*((s32 *) (inline_fn(__base_D_8002DBD0) + 0x18))) == 0) || ((*((s32 *) (inline_fn(__base_D_8002DBD0) + 8))) == 0)))
    {
      sp18 = *((f32 *) (inline_fn(&D_80075568) + 0x24));
      sp1C = *((f32 *) (inline_fn(&D_80075568) + 0x28));
      sp20 = *((f32 *) (inline_fn(&D_80075568) + 0x2C)); sp1C += *((f32 *) 0x217FE8); sp20 += *((f32 *) 0x217FE4); sp18 += *((f32 *) 0x217FE4);
      func_802403D4((f32 *)((char *)&D_80075568 + 0x24), &sp18, temp_fs0);
      __base_D_8006A510 = &D_8006A510;
      if ((*((s32 *) (inline_fn(__base_D_8006A510) + 0x78))) == 0)
      {
        do { temp_ft1f = *((f32 *) 0x217FEC); temp_v0 = (void *)((&D_80075568)); temp_v0 = (void *)((char *)temp_v0 + (s32)(0x34)); sp18 = 0.0f; sp1C = temp_ft1f; sp20 = *((f32 *) 0x217FF0); } while (0); temp_fv1 = *((f32 *) (inline_fn(&sp18) + 4)); temp_ft1 = *((f32 *) (inline_fn(&sp18) + 8)); temp_fv1f = (temp_fv1 * (*((f32 *) (inline_fn(temp_v0) + 4)))) + (temp_ft1 * (*((f32 *) (inline_fn(temp_v0) + 8)))); temp_fv0f = (temp_fv1 * (*((f32 *) (inline_fn(temp_v0) + 0x10)))) + (temp_ft1 * (*((f32 *) (inline_fn(temp_v0) + 0x14)))); temp_fv1_2 = (temp_fv1 * (*((f32 *) (inline_fn(temp_v0) + 0x1C)))) + (temp_ft1 * (*((f32 *) (inline_fn(temp_v0) + 0x20)))); sp28[0] = temp_fv1f; sp28[2] = temp_fv1_2; sp28[1] = temp_fv0f; temp_fv1 = sp18; sp28[0] = temp_fv1f + (*((f32 *) (inline_fn(&D_80075568) + 0x24))); sp28[2] = temp_fv1_2 + (*((f32 *) (inline_fn(&D_80075568) + 0x2C))); sp28[1] = temp_fv0f + (*((f32 *) (inline_fn(&D_80075568) + 0x28))); sp18 = *((f32 *) (inline_fn(&D_80075568) + 0x24));
        sp1C = *((f32 *) (inline_fn(&D_80075568) + 0x28));
        sp20 = *((f32 *) (inline_fn(&D_80075568) + 0x2C)); D_8006A5B4 = 3;
        *((f32 *) (inline_fn(&D_80075568) + 0x10)) = temp_fv1; sp1C += temp_ft1f;
        func_802403D4(&sp18, sp28, temp_fs0);
        D_80061A10 = *((s32 *) (inline_fn(__base_D_8006A510) + 0x8C));
        if ((*((s32 *) (inline_fn(__base_D_8006A510) + 0x90))) != 0)
        {
          if ((*((s32 *) (inline_fn(__base_D_8006A510) + 0x78))) != 0)
          {
            temp_fv0 = func_802C880C(*((s32 *) (inline_fn(__base_D_8006A510) + 0x90)));
            *((f32 *) (inline_fn(&D_80075568) + 0x1C)) = temp_fv0;
            if ((*((s32 **) (inline_fn(__base_D_8006A510) + 0x98))) != NULL)
            {
              if ((*((s32 *) (inline_fn(*((s32 **) (inline_fn(__base_D_8006A510) + 0x98))) + 0x18))) == 2)
              {
                *((f32 *) (inline_fn(&D_80075568) + 0x1C)) = (f32) (temp_fv0 + (*((f32 *) (inline_fn(*((s32 **) (inline_fn(*((s32 **) (inline_fn(__base_D_8006A510) + 0x98))) + 8))) + 0x1C))));
              }
            }
            if ((*((s32 *) (inline_fn(__base_D_8002DBD0) + 8))) == 0)
            {
              if ((*((s32 *) (inline_fn(__base_D_8002DBD0) + 0x18))) == 0)
              {
                var_a2 = 0x17;
                func_8023DF7C(&D_80075568, &D_80075518, var_a2, 0xA, 0x28, 2);
              }
              else
              {
                var_a2 = 0x18;
                func_8023DF7C(&D_80075568, &D_80075518, var_a2, 0xA, 0x28, 2);
              }
            }
            else
              if ((*((s32 *) (inline_fn(__base_D_8002DBD0) + 0x18))) == 0)
            {
              var_a2 = 0x19;
              func_8023DF7C(&D_80075568, &D_80075518, var_a2, 0xA, 0x28, 2);
            }
          }
          else
          {
            goto block_19;
          }
        }
        else
        {
          goto block_19;
        }
      }
      else
      {
        block_19:
        D_8007553A = 0x4A;

      }
    }
  }
}

