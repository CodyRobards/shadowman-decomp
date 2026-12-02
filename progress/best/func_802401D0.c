s32 func_8024059C();
s32 func_80240A80();
s32 func_802412CC();
s32 func_80241838();
s32 func_80241A24();
extern void *D_8005E9EC;
extern s32 D_8005E9F0;
extern void *D_80061A10;
extern unsigned char D_8006A510;
extern s32 D_8006A588;
extern s32 D_8006A5B4;
extern s32 D_8006A5B8;
extern s32 D_8006A5C0;
extern f32 D_8006A6DC;
typedef struct 
{
  unsigned char pad_0[100];
  void *field_64;
  unsigned char pad_68[4];
  int field_6C;
} __repair_record_D_8005E9EC;
inline static s8 *inline_fn(unsigned char arg0)
{
  return (s8 *) arg0;
}

f32 func_802401D0(s32 arg0, s32 arg1_in, s32 arg2)
{
  s32 arg1;
  char *var_a0;
  char *var_v0;
  char *var_v0_2;
  volatile unsigned int pad;
  char *var_v1;
  f32 var_fv0;
  void *temp_a0;
  arg1 = arg1_in;
  D_8006A5B8 += 1;
  temp_a0 = ((__repair_record_D_8005E9EC *) D_8005E9EC)->field_64;
  D_80061A10 = temp_a0;
  D_8005E9F0 = ((__repair_record_D_8005E9EC *) D_8005E9EC)->field_6C;
  if ((temp_a0 == NULL) || ((*((u8 *) (((s8 *) temp_a0) + 0x3E))) != 2))
  {
    D_8006A588 = 0;
    return 0.0f;
  }
  if (D_8006A5B4 & 1)
  {
    func_80241838(arg0, arg1, arg2, &D_8006A510);
    var_fv0 = 0.0f;
    if ((*((f32 *) (inline_fn(D_8006A510) + 0x58))) != 0.0f)
    {
      func_80240A80(0);
      func_80241A24(&D_8006A510);
      var_v0 = &D_8006A5C0;
      var_a0 = &D_8006A510;
      __repair_rows:
      {
        *((s32 *) (((s8 *) var_v0) + 0)) = (s32) (*((s32 *) (((s8 *) var_a0) + 0)));
        *((s32 *) (((s8 *) var_v0) + 4)) = (s32) (*((s32 *) (((s8 *) var_a0) + 4)));
        *((s32 *) (((s8 *) var_v0) + 8)) = (s32) (*((s32 *) (((s8 *) var_a0) + 8)));
        *((s32 *) (((s8 *) var_v0) + 0xC)) = (s32) (*((s32 *) (((s8 *) var_a0) + 0xC)));
        var_a0 += 0x10;
        var_v0 += 0x10;
      }

      if (var_a0 != (D_8006A510 + 0xA0))
      {
        goto __repair_rows;
      }
      goto block_7;
    }
  }
  else
  {
    block_7:
    if (D_8006A5B4 & 2)
    {
      func_8024059C(arg0, arg1);
      var_fv0 = 0.0f;
      if ((*((f32 *) (inline_fn(D_8006A510) + 0x58))) != 0.0f)
      {
        func_802412CC();
        goto block_10;
      }
    }
    else
    {
      block_10:
      if ((D_8006A5B4 & 3) == 3)
      {
        if ((*((f32 *) (inline_fn(D_8006A5C0) + 0x7C))) < D_8006A6DC)
        {
          loop_goto_1:
          {
            var_v1 = &D_8006A510;
          }
          if (0)
          {
              goto loop_goto_1;
          }
          var_v0_2 = &D_8006A5C0;
          __repair_rows_:
          {
            *((s32 *) (((s8 *) var_v1) + 0)) = (s32) (*((s32 *) (((s8 *) var_v0_2) + 0)));
            *((s32 *) (((s8 *) var_v1) + 4)) = (s32) (*((s32 *) (((s8 *) var_v0_2) + 4)));
            *((s32 *) (((s8 *) var_v1) + 8)) = (s32) (*((s32 *) (((s8 *) var_v0_2) + 8)));
            *((s32 *) (((s8 *) var_v1) + 0xC)) = (s32) (*((s32 *) (((s8 *) var_v0_2) + 0xC)));
            var_v0_2 += 0x10;
          }

          do
          {
            var_v1 += 0x10;
            if (var_v0_2 != (D_8006A5C0 + 0xA0))
            {
              goto __repair_rows_;
            }
          }
          while (0);
        }
      }

      var_fv0 = 0.0f;
      if ((*((f32 *) (((s8 *) D_8006A510) + 0x7C))) != (*((f32 *) (inline_fn(D_8006A510) + 0x64))))
      {
        var_fv0 = *((f32 *) (((s8 *) D_8006A510) + 0x7C));
      }
    }

  }
  return var_fv0;
}

