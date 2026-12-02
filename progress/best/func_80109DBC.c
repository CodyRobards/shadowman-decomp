typedef struct { f32 x, y, z; } Vec3_9DBC;
Vec3_9DBC *func_801043F8();
s32 func_80104E4C();
void func_80109870();
void func_80109918();
s32 func_80113AD0();
s32 func_8023646C();
s16 func_8023648C();
s32 func_802364D0();
extern u32 D_8005EA0C;
extern s32 D_8004DF44;
extern const s32 D_8005E9FC;

void func_80109DBC(void)
{
  s32 __repair_entry_r;
  s16 n;
  Vec3_9DBC *p;
  f32 *z;
  u8 saved;
  u8 c;
  u8 r;
  s16 a;
  u8 b;

  if (D_8004DF44 != -1)
  {
    s32 *global;
    func_80104E4C(D_8005E9FC, D_8004DF44, 0);
    n = func_802364D0(D_8005E9FC);
    func_802364D0(D_8005E9FC);
    global = &D_8005EA0C;
    saved = ((u8 *)global)[3];
    p = func_801043F8(n * 0xC, 2, 0);
    z = &p->z;
    while (--n != -1)
    {
      D_8005EA0C = func_8023646C(D_8005E9FC);
      p->x = func_802364D0(D_8005E9FC);
      z[-1] = func_802364D0(D_8005E9FC);
      z[0] = func_802364D0(D_8005E9FC);
      switch (func_8023646C(D_8005E9FC))
      {
        __repair_entry_r = r;
        case 0:
          func_80109918(p, 0x7F, func_8023648C(D_8005E9FC));
          p++; z += 3;
          break;
        case 1:
          c = func_8023646C(D_8005E9FC);
          do { do { a = func_8023648C(D_8005E9FC);
          b = func_8023646C(D_8005E9FC);
          r = func_80113AD0() % c;
          do { while (--c != 0xFF)
          {
            do { do { do { if (c == __repair_entry_r)
            {
              do { do { do { do { do { func_80109870(p, func_8023648C(D_8005E9FC), a, b); } while (0); } while (0); } while (0); } while (0); } while (0);
            }
            else
            {
              func_8023648C(D_8005E9FC);
            } } while (0); } while (0); } while (0);
          } } while (0);
          p++; z += 3; } while (0); } while (0);
          break;
        default:
          p++; z += 3;
          break;
      }
    }
    D_8005EA0C = saved;
  }
}

