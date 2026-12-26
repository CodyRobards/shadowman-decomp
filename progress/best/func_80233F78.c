void func_80234780(void);
void func_80239AEC(f32 *, f32 *);
void func_80239D9C(f32 *, f32 *);
extern void *D_8005EA2C;
typedef struct 
{
  f32 m0;
  f32 m4;
  f32 m8;
  char padC[0x30];
  f32 m3C;
  f32 m40;
  f32 m44;
  f32 m48;
  f32 m4C;
  f32 m50;
  f32 m54;
  f32 m58;
  f32 m5C;
  f32 m60;
  volatile f32 m64;
  volatile f32 m68;
  f32 m6C;
  char pad70[0x20];
  f32 m90;
  f32 m94;
  f32 m98;
  f32 m9C;
  f32 mA0;
  f32 mA4;
  f32 mA8;
  f32 mAC;
  f32 mB0;
  f32 mB4;
  f32 mB8;
  f32 mBC;
  f32 mC0;
  f32 mC4;
  f32 mC8;
  f32 mCC;
  volatile f32 mD0;
  volatile f32 mD4;
  char padD8[0x4];
  f32 mDC;
  char padE0[0x1C];
  f32 mFC;
  f32 m100;
  f32 m104;
} Rec_func_80233F78_arg0;

static inline void project(f32 *dst, const f32 *p, const f32 *m)
{
    f32 x = p[0], y = p[1], z = p[2];
    dst[0] = (x * m[0] + y * m[1]) + z * m[2];
    dst[1] = (x * m[3] + y * m[4]) + z * m[5];
    dst[2] = (x * m[6] + y * m[7]) + z * m[8];
}

void func_80233F78(void *arg0)
{
    Rec_func_80233F78_arg0 *cam = arg0;
    f32 work[3];
    f32 sx, sy;
    f32 temp_f11, temp_f0, temp_f0_2;
    f32 *angles, *first, *second;
    f32 temp;
    f32 temp2;
  loop_goto_1:
  {
    {
      {
        {
          temp = cam->mFC * *((f32 *) 0x2022F4);
          temp_f11 = temp;
        }
      }
    }
  }
  if (0)
  {
      goto loop_goto_1;
  }
  angles = arg0 + 0x18;
  first = arg0 + 0x3C;
  temp_f0 = cam->m100 * *((f32 *) 0x2022F4);
  D_8005EA2C = arg0;
  cam->mCC = temp_f11;
  cam->mD0 = temp_f0;
  cam->mD4 = (f32) (-temp_f0);
  temp_f0_2 = cam->mCC / cam->mD0;
  cam->mDC = temp_f0_2;
  cam->m104 = (f32) ((*((f32 *) 0x2022F8)) / temp_f0_2);
    func_80239D9C(angles, first);
    second = &cam->m6C;
    func_80239AEC(angles, second);
    project(work, &cam->m0, first);
    cam->m60 = -work[0];
    cam->m64 = -work[1];
    cam->m68 = -work[2];
    project(work, &cam->m0, second);
    cam->m90 = -work[0];
    cam->m94 = -work[1];
    cam->m98 = -work[2];

    temp2 = cam->m3C;
    sx = *(volatile f32 *)&cam->mCC;
    cam->m9C = temp2 * sx;
    cam->mA0 = cam->m40 * sx;
    cam->mA4 = cam->m44 * sx;
    cam->mC0 = *(f32 *)&cam->mCC * cam->m60;
    sy = cam->mD4;
    cam->mA8 = cam->m48 * sy;
    cam->mAC = cam->m4C * sy;
    cam->mB0 = cam->m50 * sy;
    cam->mC4 = cam->m64 * cam->mD4;
    cam->mB8 = cam->m58;
    cam->mB4 = cam->m54;
    cam->mBC = cam->m5C;
    {
        do { cam->mC8 = cam->m68; func_80234780(); } while (0);
    }
}

