typedef struct 
{
  s16 a;
  u16 b;
} E;
extern E D_8004ECB4[];
extern E D_8004ED0C[];
char func_80262ADC(void *arg0, s32 arg1)
{
  E *tab;
  s32 idx;
  E *e;
  s32 temp;
  s32 temp2;
  switch (arg1)
  {
 do { do { case 3: temp2 = ((s32 *) arg0)[6]; do { temp = temp2; idx = temp; } while (0); tab = D_8004ED0C; break; case 4: idx = ((s32 *) arg0)[6]; tab = D_8004ECB4; break; default: return 0; } while (0); } while (0);
  }

  e = (E *) (((s32) tab) + (idx << 2));
  if (e->a != 0)
  {
    e->b = *(*((u16 **) arg0));
    return 1;
  }
  e->a = *(*((u16 **) arg0));
  return 1;
}
