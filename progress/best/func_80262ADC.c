typedef struct 
{
  s16 a;
  u16 b;
} E;
extern E D_8004ECB4[];
extern E D_8004ED0C[];
s32 func_80262ADC(s32 *arg0, s32 arg1)
{
  E *tab;
  E *e;
  s32 idx;
  switch (arg1)
  {
    case 3:
      idx = arg0[6];
      tab = D_8004ED0C;
      break;

    case 4:
 do { idx = arg0[6]; } while (0);
      tab = D_8004ECB4;
      break;

    default:
      return 0;

  }

  e = &tab[idx];
  if (e->a == 0)
  {
    e->a = *(*((u16 **) arg0));
  }
  else
  {
    e->b = *(*((u16 **) arg0));
  }
  return 1;
}
