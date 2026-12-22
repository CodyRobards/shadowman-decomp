f32 func_801132A0(f32);
f32 func_80113BE0(f32);
void *func_8021E37C(s32);
s32 func_8022E6D0(void *, s32, s32, void *);
s32 func_80296738(s32);
s32 func_80297174(void *, s32);
extern s32 D_8002C1B0;
extern s32 D_8007DB78;
inline static char *inline_fn(void *arg0)
{
  return (char *) arg0;
}

typedef struct { f32 v; } Field_f32;
typedef struct { s16 v; } Field_s16;
typedef struct { s32 v; } Field_s32;
typedef struct { s8 v; } Field_s8;
typedef struct { u8 v; } Field_u8;
void func_802A12A8(void *arg0)
{
  s32 key;
  u32 sp10;
  f32 temp_f0;
  f32 temp_f0_2;
  f32 temp_f0_3;
  f32 temp_f0_4;
  f32 temp_f0_5;
  f32 temp_f20;
  f32 temp_f20_2;
  f32 temp_f21;
  f32 temp_f2;
  f32 temp_f2_2;
  f32 temp_f7;
  f32 temp_f7_2;
  f32 temp_f7_3;
  f32 temp_f7_4;
  f32 temp_f7_5;
  s32 *var_v0;
  s32 temp_f4;
  s32 temp_f4_2;
  s32 temp_f4_3;
  s32 temp_f4_4;
  s32 temp_v0;
  s32 temp_v1;
  s32 var_a3;
  s32 var_v1;
  u8 var_a0;
  u8 var_v1_2;
  void *temp_a2;
  void *temp_v0_2;
  if (((((Field_s8 *) (((char *) arg0) + 0x73))->v)) == 0)
  {
    f32 extent = *((f32 *) (inline_fn(arg0) + 0x50));
    f32 fade_width = *((f32 *) 0x215F64);
    f32 fade_start = extent - fade_width;
    temp_f0 = *((f32 *) (inline_fn(arg0) + 0x54));
    if (fade_start < temp_f0)
    {
      *((f32 *) (inline_fn(arg0) + 0x4C)) = (f32) (((fade_width - (temp_f0 - fade_start)) * ((((Field_f32 *) (((char *) arg0) + 0xC))->v))) * (*((f32 *) 0x215F68)));
    }
    else
    {
      *((f32 *) (inline_fn(arg0) + 0x4C)) = (f32) (*((f32 *) (inline_fn(arg0) + 0xC)));
      (((Field_s8 *) (((char *) arg0) + 0x73))->v) = (s8) (((u8) ((((Field_s8 *) (((char *) arg0) + 0x73))->v))) + 1);
    }
  }
  temp_f0_2 = ((((Field_f32 *) (((char *) arg0) + 0x54))->v)) - (*((f32 *) (inline_fn(&D_8007DB78) + 0x14)));
  *((f32 *) (inline_fn(arg0) + 0x54)) = temp_f0_2;
  if (temp_f0_2 <= 0.0f)
  {
    *((f32 *) (inline_fn(arg0) + 0x54)) = 0.0f;
  }
  *((f32 *) (inline_fn(arg0) + 0)) = (f32) (((((Field_f32 *) (((char *) arg0) + 0))->v)) + (((((Field_f32 *) (((char *) arg0) + 0x18))->v)) * (*((f32 *) (inline_fn(&D_8007DB78) + 0x14)))));
  __repair_rows: {
    *((f32 *) (inline_fn(arg0) + 4)) = (f32) ((*((f32 *) (inline_fn(arg0) + 4))) + (((((Field_f32 *) (((char *) arg0) + 0x1C))->v)) * ((((Field_f32 *) (((char *) (&D_8007DB78)) + 0x14))->v))));
  }
if (0) goto __repair_rows;
  *((f32 *) (inline_fn(arg0) + 8)) = (f32) (((((Field_f32 *) (((char *) arg0) + 8))->v)) + (((((Field_f32 *) (((char *) arg0) + 0x20))->v)) * (*((volatile f32 *) (inline_fn(&D_8007DB78) + 0x14)))));
  if (!((*((u8 *) (inline_fn(arg0) + 0x72))) & 1))
  {
    (((Field_f32 *) (((char *) arg0) + 0x1C))->v) = (f32) ((*((f32 *) (inline_fn(arg0) + 0x1C))) - ((*((volatile f32 *) (inline_fn(&D_8007DB78) + 0x14))) * (*((f32 *) 0x215F6C))));
  }
  (((Field_f32 *) (((char *) arg0) + 0x24))->v) = (f32) (((((Field_f32 *) (((char *) arg0) + 0x24))->v)) + ((*((f32 *) (inline_fn(arg0) + 0x30))) * ((((Field_f32 *) (((char *) (&D_8007DB78)) + 0x14))->v))));
  do { *((f32 *) (inline_fn(arg0) + 0x28)) = (f32) ((*((f32 *) (inline_fn(arg0) + 0x28))) + ((*((f32 *) (inline_fn(arg0) + 0x34))) * (*((f32 *) (inline_fn(&D_8007DB78) + 0x14)))));
  temp_f7 = *((f32 *) (inline_fn(arg0) + 0x38)) * *((volatile f32 *) (inline_fn(&D_8007DB78) + 0x14));
  *((f32 *) (inline_fn(arg0) + 0x30)) = (f32) ((*((f32 *) (inline_fn(arg0) + 0x30))) * (*((f32 *) 0x215F70)));
  (((Field_f32 *) (((char *) arg0) + 0x2C))->v) = (((Field_f32 *) (((char *) arg0) + 0x2C))->v) + temp_f7;
  func_80297174(arg0, (((Field_s32 *) (((char *) arg0) + 0x5C))->v));
  temp_f7_2 = (((Field_f32 *) (((char *) arg0) + 0xC))->v);
  *((f32 *) (inline_fn(arg0) + 0x4C)) = (f32) (temp_f7_2 - ((((((Field_f32 *) (((char *) arg0) + 0x54))->v)) / (*((f32 *) (inline_fn(arg0) + 0x50)))) * temp_f7_2));
  temp_v0 = func_80296738(*((s32 *) (inline_fn(arg0) + 0x6C)));
  D_8002C1B0 = temp_v0; } while (0);
  if (temp_v0 != 0)
  {
    temp_f0_3 = (((((Field_f32 *) (((char *) arg0) + 0x54))->v)) / (*((f32 *) (inline_fn(arg0) + 0x50)))) * (*((f32 *) 0x215F74));
    temp_f7_3 = *((f32 *) 0x215F78);
    if (!(temp_f7_3 <= temp_f0_3))
    {
      var_v1 = (s32) temp_f0_3;
      sp10 = var_v1;
    }
    else
    {
      var_v1 = ((s32) (temp_f0_3 - temp_f7_3)) | 0x80000000;
      sp10 = var_v1;
    }
    if (var_v1 != 0)
    {
      temp_v0_2 = func_8021E37C(4);
      if (temp_v0_2 != NULL)
      {
    u8 var_t0;
        f32 angle = *((volatile f32 *) (inline_fn(arg0) + 0x24));
        temp_f20 = *((f32 *) 0x215F7C);
        temp_f20_2 = func_801132A0(angle * temp_f20);
        temp_f0_4 = *((volatile f32 *) (inline_fn(arg0) + 0x24)) * temp_f20;
        temp_f21 = *((f32 *) 0x215F80);
        temp_f20_2 = (*((f32 *) (inline_fn(arg0) + 0x4C))) * (temp_f20_2 * temp_f21);
        temp_f0_4 = func_80113BE0(temp_f0_4) * temp_f21;
        *((s16 *) (inline_fn(temp_v0_2) + 4)) = 0;
        *((s16 *) (inline_fn(temp_v0_2) + 0x14)) = 0;
        (((Field_s16 *) (((char *) temp_v0_2) + 0x24))->v) = 0;
        (((Field_s16 *) (((char *) temp_v0_2) + 0x34))->v) = 0;
        temp_f4 = (s32) temp_f20_2;
        temp_f4_2 = (s32) (-temp_f20_2);
        temp_f7_4 = (*((f32 *) (inline_fn(arg0) + 0x4C))) * temp_f0_4;
        *((s16 *) (inline_fn(temp_v0_2) + 0)) = (s16) temp_f4;
        (((Field_s16 *) (((char *) temp_v0_2) + 0x12))->v) = (s16) temp_f4_2;
        (((Field_s16 *) (((char *) temp_v0_2) + 0x20))->v) = (s16) temp_f4_2;
        *((s16 *) (inline_fn(temp_v0_2) + 0x32)) = (s16) temp_f4;
        temp_f4_3 = (s32) temp_f7_4;
        *((s16 *) (inline_fn(temp_v0_2) + 2)) = (s16) temp_f4_3;
        *((s16 *) (inline_fn(temp_v0_2) + 0x10)) = (s16) temp_f4_3;
        temp_f4_4 = (s32) (-temp_f7_4);
        *((s16 *) (inline_fn(temp_v0_2) + 0x22)) = (s16) temp_f4_4;
        (((Field_s16 *) (((char *) temp_v0_2) + 0x30))->v) = (s16) temp_f4_4;
        var_v1_2 = *((u8 *) (inline_fn(arg0) + 0x68));
        var_a0 = *((u8 *) (inline_fn(arg0) + 0x69));
        var_t0 = *((u8 *) (inline_fn(arg0) + 0x6A));
        if (!((*((u8 *) (inline_fn(arg0) + 0x72))) & 2))
        {
          temp_f2_2 = ((((Field_f32 *) (((char *) arg0) + 0x54))->v)) / (*((f32 *) (inline_fn(arg0) + 0x50)));
          var_v1_2 = (u8) ((s32) (((f32) var_v1_2) * temp_f2_2));
          var_a0 = (u8) ((s32) (((f32) var_a0) * temp_f2_2));
          var_t0 = (u8) ((s32) (((f32) var_t0) * temp_f2_2));
        }
        temp_f0_5 = (((Field_f32 *) (((char *) arg0) + 0x58))->v);
        temp_f7_5 = *((f32 *) 0x215F84);
        if (!(temp_f7_5 <= temp_f0_5))
        {
          var_v0 = (s32 *) 0x80030000;
          var_a3 = (s32) temp_f0_5;
        }
        else
        {
          key = (s32) (temp_f0_5 - temp_f7_5);
          var_a3 = key;
            var_a3 |= 0x80000000; do
          {
            var_v0 = &D_8002C1B0;
          }
          while (0);
        }
        *((s16 *) (inline_fn(temp_v0_2) + 6)) = 0;
        (((Field_s16 *) (((char *) temp_v0_2) + 0x16))->v) = 0;
        temp_a2 = (void *) *((u8 *) &sp10 + 3); temp_v1 = (((var_v1_2 << 0x18) + ((var_a0 & 0xFF) << 0x10)) + ((var_t0 & 0xFF) << 8)) + (u32) temp_a2;
        (((Field_s16 *) (((char *) temp_v0_2) + 0xA))->v) = 0;
        *((s32 *) (inline_fn(temp_v0_2) + 0xC)) = temp_v1;
        { s32 *__fence_var_v0; do { __fence_var_v0 = var_v0; } while (0); temp_a2 = ((*__fence_var_v0)) + ((var_a3 + (var_a3 * 0xF))); }
        *((s16 *) (inline_fn(temp_v0_2) + 8)) = (s16) ((*((u8 *) (inline_fn(temp_a2) + 4))) << 6);
        *((s16 *) (inline_fn(temp_v0_2) + 0x18)) = (s16) ((*((u8 *) (inline_fn(temp_a2) + 4))) << 6);
        *((s32 *) (inline_fn(temp_v0_2) + 0x1C)) = temp_v1;
        *((s16 *) (inline_fn(temp_v0_2) + 0x26)) = 0;
        *((s16 *) (inline_fn(temp_v0_2) + 0x28)) = 0;
        (((Field_s16 *) (((char *) temp_v0_2) + 0x1A))->v) = (s16) (((((Field_u8 *) (((char *) temp_a2) + 5))->v)) << 6);
        (((Field_s32 *) (((char *) temp_v0_2) + 0x2C))->v) = temp_v1;
        (((Field_s16 *) (((char *) temp_v0_2) + 0x36))->v) = 0;
        *((s16 *) (inline_fn(temp_v0_2) + 0x3A)) = 0;
        *((s16 *) (inline_fn(temp_v0_2) + 0x38)) = 0;
        (((Field_s32 *) (((char *) temp_v0_2) + 0x3C))->v) = temp_v1;
        *((s16 *) (inline_fn(temp_v0_2) + 0x2A)) = (s16) (((((Field_u8 *) (((char *) temp_a2) + 5))->v)) << 6);
        func_8022E6D0(temp_v0_2, var_a3, 6, arg0);
      }
    }
  }
}


