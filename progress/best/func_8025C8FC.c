extern s32 D_8002D2B4;
extern s32 D_80074BB0;
extern s32 D_8005EA14;
extern u8 D_800305F4;
extern u8 D_800305F5;
extern u8 D_800305F6;
extern u8 D_800305F7;
extern s32 D_800305C4;
extern s32 D_80075568;
extern s8 D_800755D9;
extern s8 D_80075F21;
void func_802D0B28(s32, s32, s32);
typedef struct 
{
  s32 v;
} Field_s32;
inline static s8 *inline_fn()
{
  return (s8 *) (&D_800305C4);
}

void func_8025C8FC(void)
{
    s32 *__base_D_800305C4;
  s32 state;
  s8 a1;
  s32 v0;
  s32 v0_entry;
  s32 *temp;
  s8 *temp2;
  state = D_80074BB0;
  v0_entry = 0;
  if (state == 7)
  {
    goto label7;
  }
  if (state < 8)
  {
    if (state == 6)
    {
      goto label6;
    }
    v0_entry = 0x80070000;
    goto label_done;
  }
  if (state == 8)
  {
    goto label8;
  }
  if (state == 10)
  {
    goto label10;
  }
  v0_entry = 0x80070000;
  goto label_done;
  label6:
  if (D_80075F21 != 1)
  {
    goto label_done;
  }

  __repair_rows:
  {
    temp2 = (s8 *) (&D_80075568);
    do
    {
      temp = (s32 *) (temp2 + 0x24);
      do { __base_D_800305C4 = &D_800305C4;
      *temp = ((Field_s32 *) (((s8 *) (__base_D_800305C4)) + 0))->v;
      *((s32 *) (((s8 *) (&D_80075568)) + 0x28)) = ((Field_s32 *) (((s8 *) (__base_D_800305C4)) + 4))->v;
      *((s32 *) (((s8 *) (&D_80075568)) + 0x2c)) = ((Field_s32 *) (((s8 *) (__base_D_800305C4)) + 8))->v; } while (0);
      *((u8 *) (((s8 *) (&D_80075568)) + 0x71)) = D_800305F4;
    }
    while (0);
  }

  if (0)
  {
    goto __repair_rows;
  }
  v0 = (s32) (&D_800755D9);

  
  goto label_done;
  label7:
  if (D_80075F21 != 1)
  {
    goto label_done;
  }

  *((s32 *) (((s8 *) (&D_80075568)) + 0x24)) = ((Field_s32 *) (((s8 *) (__base_D_800305C4)) + 0xc))->v;
  *((s32 *) (((s8 *) (&D_80075568)) + 0x28)) = *((s32 *) (((char *) (((s8 *) (__base_D_800305C4)) + 0x10)) + 0x0));
  *((s32 *) (((s8 *) (&D_80075568)) + 0x2c)) = ((Field_s32 *) (((s8 *) (__base_D_800305C4)) + 0x14))->v;
  *((u8 *) (((s8 *) (&D_80075568)) + 0x71)) = D_800305F5;
  v0 = (s32) (&D_800755D9);

  
  goto label_done;
  label8:
  if (D_80075F21 != 1)
  {
    goto label_done;
  }

  *((s32 *) (((s8 *) (&D_80075568)) + 0x24)) = ((Field_s32 *) (((s8 *) (__base_D_800305C4)) + 0x18))->v;
  *((s32 *) (((s8 *) (&D_80075568)) + 0x28)) = ((Field_s32 *) (((s8 *) (__base_D_800305C4)) + 0x1c))->v;
  *((s32 *) (((s8 *) (&D_80075568)) + 0x2c)) = ((Field_s32 *) (((s8 *) (__base_D_800305C4)) + 0x20))->v;
  *((u8 *) (((s8 *) (&D_80075568)) + 0x71)) = D_800305F6;
  v0 = (s32) (&D_800755D9);

  
  goto label_done;
  label10:
  if (D_80075F21 != 1)
  {
    goto label_done;
  *((s32 *) (((s8 *) (&D_80075568)) + 0x28)) = ((Field_s32 *) (inline_fn() + 0x28))->v;
  *((u8 *) (((s8 *) (&D_80075568)) + 0x71)) = D_800305F7;
  }

  *((s32 *) (((s8 *) (&D_80075568)) + 0x24)) = ((Field_s32 *) (inline_fn() + 0x24))->v;
  *((s32 *) (((s8 *) (&D_80075568)) + 0x2c)) = ((Field_s32 *) (inline_fn() + 0x2c))->v;
  label_set:
  v0 = (s32) (&D_800755D9);

  label_done:
  a1 = *((s8 *) v0);

  D_8002D2B4 = a1;
  func_802D0B28(D_8005EA14, a1, 1);
}

