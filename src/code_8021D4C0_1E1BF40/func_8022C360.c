#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
s32 func_80104EC4();
extern u8 *D_80059790;
extern u8 *D_800597A0;
s32 func_8022C360(s32 arg0, u8 *arg1)
{
  u16 size;
  u8 type;
  u32 count;
  u32 rest;
  u32 i;
  u32 k;
  u32 n;
  u16 *pal;
  u8 *alpha;
  u8 *dst;
  s32 idx;
  dst = *((u8 **) (arg1 + 0xC));
  func_80104EC4(&size, 2, 1, arg0);
  func_80104EC4(&type, 1, 1, arg0);
  func_80104EC4(D_80059790, size, 1, arg0);
  switch (type)
  {
    case 0:
      count = ((s32) (arg1[5] * arg1[4])) >> 1;
      alpha = D_80059790 + count + 0x20;
      pal = (u16 *) (D_80059790 + count);
      for (i = 0, k = 0; i < 0x30; i += 3, k++)
    {
      D_800597A0[i] = (pal[k] >> 10) * 8;
      D_800597A0[i + 1] = ((pal[k] >> 1) >> 1) & 0xF8;
      D_800597A0[i + 2] = (((u8) pal[k]) & 0x1F) * 8;
    }

      for (i = 0; i < count; i++)
    {
      idx = (D_80059790[i] >> 4) * 3;
      *(dst++) = D_800597A0[idx];
      *(dst++) = D_800597A0[idx + 1];
      *(dst++) = D_800597A0[idx + 2];
      *(dst++) = alpha[i * 2];
      idx = (D_80059790[i] & 0xF) * 3;
      *(dst++) = D_800597A0[idx];
      *(dst++) = D_800597A0[idx + 1];
      *(dst++) = D_800597A0[idx + 2];
      *(dst++) = alpha[(i * 2) + 1];
    }

      break;

    case 1:
 __repair_rows: { count = arg1[5] * arg1[4]; rest = size - (count * 2); { u8 *base = D_80059790 + count; alpha = base + rest; pal = (u16 *) base; } do { rest = ((rest >> 1) << 1) + (rest >> 1); for (i = 0, k = 0; i < rest; i += 3, k++) { D_800597A0[i] = (pal[k] >> 10) * 8; D_800597A0[i + 1] = (pal[k] >> 2) & 0xF8; D_800597A0[i + 2] = (((u8) pal[k]) & 0x1F) * 8; } for (i = 0; i < count; i++) { idx = D_80059790[i] * 3; *(dst++) = D_800597A0[idx]; *(dst++) = D_800597A0[idx + 1]; *(dst++) = D_800597A0[idx + 2]; *(dst++) = alpha[i]; } } while (0); }
if (0) goto __repair_rows;
      break;

    case 2:
      count = arg1[5] * arg1[4];
      alpha = D_80059790 + (count * 2);
      i = 0;
      if (i < count) {
        pal = (u16 *) D_80059790;
        do {
      *(dst++) = (pal[i] >> 10) * 8;
      *(dst++) = (pal[i] >> 2) & 0xF8;
      *(dst++) = (((u8) pal[i]) & 0x1F) * 8;
      *(dst++) = alpha[i];
        } while (++i < count);
      }

      break;

  }

  return (size + 6) & 0xFFFF;
}

