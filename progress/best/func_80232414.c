extern f32 D_8005E9B0;
extern f32 D_8005E9B4;
extern f32 D_8005E9B8;
s32 func_80225E2C(void *, s32);
s32 func_80232664(s16);
s32 func_802327B4(void *, s32);
s32 func_80232D34(void *);
extern s32 D_8002D2B0;
extern s32 D_8005E9BC;
extern struct 
{
  char a[4];
  s32 b;
  s32 c;
} *D_8005E9F0;
void func_80232414(s32 a, s32 b)
{
    f32 *__base_D_8005E9B0;
  s32 t;
  s32 idx;
  void *p;
  do
  {
    if (a < 0)
    {
      idx = ~a;
      if (!D_8002D2B0)
      {
        t = 1;
      }
      else
      {
        p = (void *) (*((s32 *) (D_8002D2B0 + (idx >> 3)))); t = (u32) p & (1 << (idx & 7));
      }
      if (t)
      {
        p = (void *) (((char *) ((void *) ((char *) D_8005E9F0->c))) + ((s32) (idx * 40))); t = func_802327B4(((char *) p) + 12, idx);
        if (t != (-1))
        {
          func_80232D34(((char *) p) + 12);
          func_80225E2C(p, t != 0);
        }
      }
    }
    else
    {
      p = ((char *) D_8005E9F0->b) + (a * 34);
      do
      {
        t = func_802327B4(((char *) p) + 14, a);
        do
        {
          do
          {
            if (t != (-1))
            {
              {
                s32 q;
                s32 z;
                if (t)
                {
                  q = (*((s16 *) p)) * 16; q += D_8005E9BC;
                  z = 1;
                  __base_D_8005E9B0 = &D_8005E9B0;
                  if ((((((*((f32 *) q)) * (*__base_D_8005E9B0)) + ((*((f32 *) (q + 4))) * D_8005E9B4)) + ((*((f32 *) (q + 8))) * D_8005E9B8)) + (*((f32 *) (q + 12)))) < 0)
                  {
                    z = 0;
                  }
                  if (!z)
                  {
                    func_80232414(*((s16 *) (p + 4)), t);
                    func_80232414(*((s16 *) (p + 8)), t);
                  }
                  else
                  {
                    func_80232414(*((s16 *) (p + 8)), t);
                    func_80232414(*((s16 *) (p + 4)), t);
                  }
                }
                else
                {
                  q = ((*((s16 *) p)) * 16) + D_8005E9BC;
                  z = 1;
                  if ((((((*__base_D_8005E9B0) * (*((f32 *) q))) + ((*((f32 *) (q + 4))) * D_8005E9B4)) + ((*((f32 *) (q + 8))) * D_8005E9B8)) + (*((f32 *) (q + 12)))) < 0)
                  {
                    z = 0;
                  }
                  if (!(z))
                  {
                    func_80232664(*((s16 *) (p + 4)));
                    func_80232664(*((s16 *) (p + 8)));
                  }
                  else
                  {
                    func_80232664(*((s16 *) (p + 8)));
                    func_80232664(*((s16 *) (p + 4)));
                  }
                }
              }
            }
          }
          while (0);
        }
        while (0);
      }
      while (0);
    }
  }
  while (0);
}

