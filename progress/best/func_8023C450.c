extern float D_8002D418;
extern float D_8002D41C;
extern float D_8002D410;
extern float D_8002D414;
extern unsigned short D_8006A4DA;
extern unsigned short D_8006A4D8;
extern unsigned short D_8006A4DC;
extern unsigned short D_8006A4DE;
extern unsigned short D_8006A4D2;
extern unsigned short D_8006A4D4;
extern unsigned short D_8006A4D6;
extern unsigned short D_8006A4E0;
extern unsigned short D_8006A4E2;
extern unsigned short D_8006A4D0;
extern unsigned short D_8006A4E8;
extern unsigned short D_8006A4EA;
extern unsigned short D_8006A4E4;
extern unsigned short D_8006A4E6;
extern unsigned short D_8006A4EC;
extern char D_25D6EC[];
extern s32 D_8002D420;
extern s32 D_8002D424;
extern s32 D_80052778[3];
extern char D_80058F08[];
extern s32 D_800753E4[3];
struct __rows_D_80058F08_4
{
  char pad[0x1a8];
  struct 
  {
    s32 m0;
  } e[1];
};
inline static char *inline_fn(char *arg0)
{
  return (char *) arg0;
}

inline static s8 *inline_fn2(char *arg0, int arg1)
{
  return (s8 *) (((char *) arg0) + arg1);
}

void func_8023C450(void)
{
  f32 temp_fv0;
  s32 temp_v1_5;
  s32 var_a1;
  s32 var_a2;
  s8 temp_v1;
  s8 temp_v1_2;
  s8 temp_v1_3;
  s8 temp_v1_4;
  float *__base_D_8002D41C;
  float *__base_D_8002D41C_b1;
  float *__base_D_8002D410;
  float *__base_D_8002D410_b1;
  float *__base_D_8002D418;
    float *__base_D_8002D414;

    __base_D_8002D414 = &D_8002D414;
  __base_D_8002D418 = &D_8002D418;
  __base_D_8002D410 = &D_8002D410;
  __base_D_8002D41C = &D_8002D41C;
  var_a2 = 0;
  var_a1 = 0;
  if (D_800753E4[0] == 2)
  {
    var_a2 = D_80052778[0] == ((s32) (&D_25D6EC));
  }
  temp_v1 = *((s8 *) (inline_fn(((var_a2 & 0xFF) * 6) + D_80058F08) + 0x191));
  do { if (temp_v1 >= 0x1F)
  {
    var_a1 = 1;
    if (temp_v1 < 0x4B)
    {
      *__base_D_8002D418 = ((f32) temp_v1) - (*((f32 *) 0x2025BC));
    }
    else
    {
      *__base_D_8002D418 = *((f32 *) 0x2025C0);
    }
    *__base_D_8002D418 = (f32) ((*__base_D_8002D418) * (*((f32 *) 0x2025C4)));
  } } while (0);
  temp_v1_2 = *inline_fn2(((var_a2 & 0xFF) * 6) + D_80058F08, 0x191);
  if (temp_v1_2 < (-0x1E))
  {
    var_a1 |= 2;
    if (temp_v1_2 >= (-0x4A))
    {
      *__base_D_8002D41C = ((f32) temp_v1_2) + (*((f32 *) 0x2025C8));
    }
    else
    {
      *__base_D_8002D41C = *((f32 *) 0x2025CC);
    }
    *__base_D_8002D41C = (f32) ((*__base_D_8002D41C) * (*((f32 *) 0x2025D0)));
  }
  temp_v1_3 = *inline_fn2(((var_a2 & 0xFF) * 6) + D_80058F08, 0x190);
  if (temp_v1_3 < (-0x1E))
  {
    var_a1 |= 4;
    if (temp_v1_3 >= (-0x4A))
    {
      *__base_D_8002D410 = ((f32) temp_v1_3) + (*((f32 *) 0x2025D4));
    }
    else
    {
      *__base_D_8002D410 = *((f32 *) 0x2025D8);
    }
    *__base_D_8002D410 = (f32) ((*__base_D_8002D410) * (*((f32 *) 0x2025DC)));
  }
  temp_v1_4 = *inline_fn2(((var_a2 & 0xFF) * 6) + D_80058F08, 0x190);
  if (temp_v1_4 >= 0x1F)
  {
    var_a1 |= 8;
    if (temp_v1_4 < 0x4B)
    {
      (*__base_D_8002D414) = ((f32) temp_v1_4) - (*((f32 *) 0x2025E0));
    }
    else
    {
      (*__base_D_8002D414) = *((f32 *) 0x2025E4);
    }
    (*__base_D_8002D414) = (f32) ((*__base_D_8002D414) * (*((f32 *) 0x2025E8)));
  }
  if ((D_8006A4DA != 0) && (((struct __rows_D_80058F08_4 *) D_80058F08)->e[var_a2].m0 & D_8006A4DA))
  {
    var_a1 |= 0x8000;
  }
  if ((D_8006A4D8 != 0) && (((struct __rows_D_80058F08_4 *) D_80058F08)->e[var_a2].m0 & D_8006A4D8))
  {
    var_a1 |= 0x40;
  }
  if ((D_8006A4DC != 0) && (((struct __rows_D_80058F08_4 *) D_80058F08)->e[var_a2].m0 & D_8006A4DC))
  {
    var_a1 |= 0x400;
  }
  if ((D_8006A4DE != 0) && (((struct __rows_D_80058F08_4 *) D_80058F08)->e[var_a2].m0 & D_8006A4DE))
  {
    var_a1 |= 0x2000;
  }
  if ((D_8006A4D2 != 0) && (((struct __rows_D_80058F08_4 *) D_80058F08)->e[var_a2].m0 & D_8006A4D2))
  {
    var_a1 |= 0x20;
  }
  if ((D_8006A4D4 != 0) && (((struct __rows_D_80058F08_4 *) D_80058F08)->e[var_a2].m0 & D_8006A4D4))
  {
    var_a1 |= 0x800000;
  }
  if ((D_8006A4D6 != 0) && (((struct __rows_D_80058F08_4 *) D_80058F08)->e[var_a2].m0 & D_8006A4D6))
  {
    var_a1 |= 0x01000000;
  }
  if ((D_8006A4E0 != 0) && (((struct __rows_D_80058F08_4 *) D_80058F08)->e[var_a2].m0 & D_8006A4E0))
  {
    var_a1 |= 0x100;
  }
  if ((D_8006A4E2 != 0) && (((struct __rows_D_80058F08_4 *) D_80058F08)->e[var_a2].m0 & D_8006A4E2))
  {
    var_a1 |= 0x200;
  }
  if ((D_8006A4D0 != 0) && (((struct __rows_D_80058F08_4 *) D_80058F08)->e[var_a2].m0 & D_8006A4D0))
  {
    var_a1 |= 0x80;
  }
  if ((D_8006A4E8 != 0) && (((struct __rows_D_80058F08_4 *) D_80058F08)->e[var_a2].m0 & D_8006A4E8))
  {
    var_a1 |= 0x40000;
  }
  if ((D_8006A4EA != 0) && (((struct __rows_D_80058F08_4 *) D_80058F08)->e[var_a2].m0 & D_8006A4EA))
  {
    var_a1 |= 0x80000;
  }
  if ((D_8006A4E4 != 0) && (((struct __rows_D_80058F08_4 *) D_80058F08)->e[var_a2].m0 & D_8006A4E4))
  {
    var_a1 |= 0x10000;
  }
  if ((D_8006A4E6 != 0) && (((struct __rows_D_80058F08_4 *) D_80058F08)->e[var_a2].m0 & D_8006A4E6))
  {
    var_a1 = var_a1 | 0x20000;
  }
  if ((D_8006A4EC != 0) && (((struct __rows_D_80058F08_4 *) D_80058F08)->e[var_a2].m0 & D_8006A4EC))
  {
    var_a1 |= 0x100000;
  }
  if (((struct __rows_D_80058F08_4 *) D_80058F08)->e[var_a2].m0 & 0x1000)
  {
    var_a1 |= 0x4000;
  }
  if (D_80052778[0] != D_25D6EC)
  {
    temp_fv0 = *((f32 *) 0x2025EC);
    *__base_D_8002D41C_b1 = temp_fv0;
    *__base_D_8002D41C_b1 = temp_fv0;
    (*__base_D_8002D414) = temp_fv0;
    *__base_D_8002D410_b1 = temp_fv0;
  }
  temp_v1_5 = D_8002D420;
  D_8002D420 = var_a1;
  D_8002D424 = var_a1 ^ (temp_v1_5 & var_a1);
}

