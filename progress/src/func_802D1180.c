extern u32 D_800458E0;
extern s32 D_8005E9FC;
s32 stream_read_u32(s32);
s16 stream_read_s16(s32);
s32 stream_read_u8(s32);
f32 stream_read_f32(s32);
s32 stream_read_color24(s32);
typedef struct 
{
  f32 f;
  s32 p;
} VE;
typedef struct E
{
  s16 type;
  s16 cnt;
  f32 a;
  f32 b;
  f32 c;
  f32 d;
  f32 e;
  f32 f;
  s32 g;
  f32 h;
  f32 i;
  f32 j;
  f32 pad2C;
  f32 pad30;
  VE *vp;
  f32 k;
  f32 l;
  s16 m;
  s16 n;
  u8 *str;
  f32 o;
  f32 p;
  s16 q;
  s16 r;
  s16 s;
  s16 pad56[3];
} E;
void func_802D1180(E *arg0, s32 arg1, s32 arg2, unsigned long arg3)
{
  u16 __repair_c_u16;
  u32 i;
  u32 k;
  u16 off;
  s32 n;
  s32 cnt;
  s32 cnt_b1;
  u8 c;
  f32 half;
  n = stream_read_s16(D_8005E9FC);
  stream_read_s16(D_8005E9FC);
  off = 0;
  stream_read_u32(D_8005E9FC);
  i = 0;
  if (D_800458E0 != 0)
  {
    do
    {
      arg0[i].type = -1;
    } while (++i < D_800458E0);
  }

  i = 0;
  if (n != 0)
  {

    do
    {
    arg0[i].type = stream_read_u8(D_8005E9FC) & 0xFF;
    arg0[i].s = stream_read_u8(D_8005E9FC) & 0xFF;
    arg0[i].m = stream_read_s16(D_8005E9FC);
    arg0[i].n = stream_read_s16(D_8005E9FC);
    arg0[i].a = stream_read_f32(D_8005E9FC);
    arg0[i].b = stream_read_f32(D_8005E9FC);
    arg0[i].c = stream_read_f32(D_8005E9FC);
    arg0[i].h = arg0[i].a; arg0[i].i = arg0[i].b; arg0[i].j = arg0[i].c;
    arg0[i].d = stream_read_s16(D_8005E9FC);
    arg0[i].e = stream_read_f32(D_8005E9FC);
    arg0[i].f = stream_read_s16(D_8005E9FC) * (1.0f / 4096.0f);
    arg0[i].o = stream_read_s16(D_8005E9FC) * (1.0f / 4096.0f);
    arg0[i].p = stream_read_s16(D_8005E9FC) * (1.0f / 4096.0f);
    arg0[i].q = stream_read_s16(D_8005E9FC);
    arg0[i].r = stream_read_s16(D_8005E9FC);
    arg0[i].k = stream_read_s16(D_8005E9FC) * (1.0f / 4096.0f);
    arg0[i].l = stream_read_s16(D_8005E9FC) * (1.0f / 4096.0f);
    arg0[i].g = stream_read_color24(D_8005E9FC);
    cnt = arg0[i].type;
    if (cnt < 6)
    {
      if (cnt >= 2)
      {
        cnt_b1 = stream_read_s16(D_8005E9FC);
        arg0[i].cnt = cnt_b1;
        arg0[i].vp = (VE *) ((*(&arg2)) + off);
        off += cnt_b1 * 8;
        while (off & 3)
        {
          off++;
        }

        for (k = 0; k < ((u32) cnt_b1); k++)
        {
          arg0[i].vp[k].p = (*(&arg3)) + (stream_read_s16(D_8005E9FC) << 3);
          arg0[i].vp[k].f = stream_read_s16(D_8005E9FC) * (1.0f / 4096.0f);
        }

      }
    }
    if (arg0[i].type == 5)
    {
      c = stream_read_u8(D_8005E9FC); __repair_c_u16 = c;
      arg0[i].str = (u8 *) ((*(&arg2)) + off);
      off += (__repair_c_u16) + 1;
      while (off & 3)
      {
        off++;
      }

      for (k = 0; k < ((u32) (__repair_c_u16)); k++)
      {
        arg0[i].str[k] = stream_read_u8(D_8005E9FC);
      }

      arg0[i].str[__repair_c_u16] = 0;
    }
    } while (++i < (u32)n);
  }
}


