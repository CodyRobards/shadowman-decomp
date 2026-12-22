extern double fabs(double);

void func_80270E5C(void);
u8 func_8026F8FC(void);
s32 func_80113AD0(void);
s32 func_80109318(s32, void *, s32, s32);
void func_8023B094(void *);
s32 func_80270090(s32);
s32 func_80270E0C(f32);
f32 func_802712B0(f32, f32);
f32 func_80272214(f32);
f32 func_80272260(void);
u8 func_8028DD98(s32, f32);
void func_8028E3E8(f32, f32, s32, f32);
s32 func_802745C4(s32, s32, s32, s32);
u8 func_80272100(s32);
void func_80271F88(s32, s32);
void func_8028E114(s32);
void func_8026F6BC(s32);
void func_80274A90(s32, void *, s32);
void func_8028DEC0(void);
s32 func_8027206C(s32, s32);
void func_8028DFC0(void);
f32 func_802701A4(f32, f32, f32, f32, f32, f32, f32);
void func_802776D8(u8);

extern u16 D_80052776;
extern void *D_8007AFF8;
extern void *D_8006A4FC;
extern f32 D_8007B250;
extern f32 D_8007B254;
extern f32 D_80075568[];
extern u8 D_80036410[];

#define PU8(o)  (*(u8  *)((s8 *)D_8007AFF8 + (o)))
#define PS8(o)  (*(s8  *)((s8 *)D_8007AFF8 + (o)))
#define PU16(o) (*(u16 *)((s8 *)D_8007AFF8 + (o)))
#define PW32(o) (*(s32 *)((s8 *)D_8007AFF8 + (o)))
#define PF32(o) (*(f32 *)((s8 *)D_8007AFF8 + (o)))
#define OF32(o) (*(f32 *)((s8 *)D_8006A4FC + (o)))
#define K(a) (*(const f32 *)(a))

void func_8028D6A0(void) {
    f32 r;
    f32 f6c;
    s16 t;
    u8 b;

    func_80270E5C();
    if (PW32(0x44) & 0x10000000) {
        return;
    }
    PW32(0x44) &= ~0x40;
    if (func_8026F8FC() == 0) {
        return;
    }
    t = PU16(0xA0) - D_80052776;
    PU16(0xA0) = t;
    if (t < 0) {
        s32 ret = func_80113AD0();
        s32 q = ret / 127;
        void *p = (s8 *)D_8006A4FC + 0x24;
        PU16(0xA0) = (ret - q * 127) + 0x7F;
        func_80109318(0x34, p, 0, q);
    }
    OF32(0x1C) = PF32(0xC0);
    func_8023B094(D_8006A4FC);
    f6c = PF32(0x6C);
    b = PU8(0x3B);
    if (b >= 2 && b != 0x15) {
        D_8007B250 = func_80272214(K(0x215440));
        if (func_8028DD98(PU8(0x3B), f6c) == 1 && PS8(0x14) <= 0) {
            PS8(0x14) = 0x1E;
            func_80270090(6);
        }
        if ((u32)(PU16(0x92) - 1) < 2) {
            r = func_80272260();
            if (r < 0.0f) {
                r += K(0x215444);
            }
            if (K(0x215448) < r) {
                r -= K(0x215448);
            }
            if (K(0x21544C) < r && r < K(0x215450)) {
                PS8(0x5C) = PS8(0x5C) * K(0x215454);
            }
            func_80270E0C(PS8(0x5C));
        } else {
            PF32(0xD0) = K(0x215458);
            if (PS8(0x5C) != 0) {
                if ((f32)fabs(PS8(0x5C)) < func_802712B0(OF32(0x1C), PU16(0x2C))) {
                    func_80270E0C(PS8(0x5C));
                    if (PU16(0x96) == 1) {
                        PF32(0xD0) = K(0x21545C);
                    } else {
                        PW32(0xD0) = 0;
                    }
                }
            }
        }
        func_8028E3E8(PF32(0xC8), PF32(0xCC), PW32(0xD0), 0.9f);
        PF32(0xC0) = OF32(0x1C);
    }
    switch (PU8(0x3B)) {
    case 0:
        func_802745C4(6, 7, 6, 0x4B);
        return;
    case 1:
        PW32(0x44) = (PW32(0x44) | 0x10000) & 0xF7FFFFFF;
        func_80272100(0x15);
        return;
    case 2:
        func_80271F88(0xC, 0x4B);
        func_8028E114(0x15);
        break;
    case 21:
        func_8026F6BC(0x25);
        func_80270090(0x14);
        break;
    case 20: {
        f32 fbc;
        f32 c4;
        void *oth;
        PF32(0xC4) = K(0x2154B8);
        func_8028DFC0();
        oth = D_8006A4FC;
        fbc = K(0x2154BC);
        do { PU16(0x92) = 0;
        PF32(0xD0) = fbc;
        PF32(0x70) = PF32(0xB0);
        PF32(0x74) = PF32(0xB4);
        PF32(0x78) = PF32(0xB8);
        D_8007B254 = func_802701A4(PF32(0xB0), PF32(0xB4), PF32(0xB8), *(f32 *)((s8 *)oth + 0x24), *(f32 *)((s8 *)oth + 0x28), *(f32 *)((s8 *)oth + 0x2C), K(0x2154C0));
        c4 = K(0x2154C4);
        if (D_8007B254 != c4) {
            PW32(0xD0) = 0;
            PF32(0x70) = D_80075568[9];
            PF32(0x74) = D_80075568[10];
            PF32(0x78) = D_80075568[11];
            PU16(0x92) = 2;
        }
        if (PU16(0x92) != 0) {
            if (D_8007B250 != c4) {
                PU16(0x92) = 1;
                PW32(0xD0) = 0;
                PF32(0x70) = D_80075568[9];
                PF32(0x74) = D_80075568[10];
                PF32(0x78) = D_80075568[11];
                PU16(0x9C) = 4;
            }
            if (D_8007B254 == c4 || D_8007B250 == c4) {
                PF32(0xD0) = fbc;
                PU16(0x92) = 0;
                PF32(0x70) = PF32(0xB0);
                PF32(0x74) = PF32(0xB4);
                PF32(0x78) = PF32(0xB8);
            }
        }
        if (PU16(0x92) != 0) {
            PU16(0x9E) = 0;
            PS8(0x5C) = 0;
            r = func_80272260();
            if (r < 0.0f) {
                r += K(0x2154C8);
            }
            if (K(0x2154CC) < r) {
                r -= K(0x2154CC);
            }
            if (r < K(0x2154D0) || K(0x2154D4) < r) {
                PW32(0x44) &= ~0x40;
                func_802776D8(PU8(0x3B));
            }
        } else {
            PS8(0x5C) = 0;
            PU16(0x9E) = 1;
            PW32(0x44) &= ~0x40;
            func_802776D8(PU8(0x3B));
        } } while (0);
        PW32(0x44) = (PW32(0x44) & ~0x10000) | 0x8000000;
        func_80270090(2);
        break;
    }
    case 12:
        func_80274A90(2, D_80036410, 2);
        func_8028DEC0();
        break;
    case 6:
        func_8027206C(0xA, 0x64);
        func_80270090(0xA);
        break;
    case 10:
        if (func_80272100(2) == 1) {
            func_8027206C(0xC, 0x4B);
        }
        break;
    }
    {
        f32 w = PF32(0x84) + K(0x2154D8);
        if (w < 0.0f) {
            w += K(0x2154DC);
        }
        if (K(0x2154E0) < w) {
            w -= K(0x2154E0);
        }
        OF32(0x1C) = w;
        func_8023B094(D_8006A4FC);
    }
}

s32 func_8028D6A0(void)
{
  f32 temp_f0;
  f32 temp_f0_2;
  f32 temp_f0_3;
  f32 temp_f20;
  f32 temp_f20_2;
  f32 var_f2;
  s32 temp_ret;
  s32 temp_v1_2;
  s32 var_v0;
  s32 temp_a0_2;
  u16 temp_v0;
  u8 temp_a0;
  u8 temp_v1;
  void **var_s0;
  void *temp_v0_2;
  s32 temp;
    { long long phantom_wide = temp_ret; }
  func_80270E5C();
  temp = *((s32 *) (((s8 *) (*((s32 **) (((s8 *) (&D_8007AFF8)) + 0)))) + 0x44));
  temp_v1_2 = temp;
  if (!(temp_v1_2 & 0x10000000))
  {
    temp_v1_2 &= ~0x40;
    *((s32 *) (((s8 *) (*((s32 **) (((s8 *) (&D_8007AFF8)) + 0)))) + 0x44)) = (s32) temp_v1_2;
    var_v0 = func_8026F8FC(*((s32 **) (((s8 *) (&D_8007AFF8)) + 0))) & 0xFF;
    if (var_v0 != 0)
    {
      temp_v0 = -(D_80052776) + (*((u16 *) (((s8 *) (*((s32 **) (((s8 *) (&D_8007AFF8)) + 0)))) + 0xA0)));
      *((u16 *) (((s8 *) (*((s32 **) (((s8 *) (&D_8007AFF8)) + 0)))) + 0xA0)) = __repair_store_halfword(temp_v0);
      if (((s16) temp_v0) < 0)
      {
        temp_ret = func_80113AD0();
        *((u16 *) (((s8 *) (*((s32 **) (((s8 *) (&D_8007AFF8)) + 0)))) + 0xA0)) = (u16) ((temp_ret % 127) + 0x7F);
        func_80109318(0x34, D_8006A4FC + 0x24, 0, temp_ret / 127);
      }
      *((f32 *) (((s8 *) D_8006A4FC) + 0x1C)) = (f32) (*((f32 *) (((s8 *) (*((s32 **) (((s8 *) (&D_8007AFF8)) + 0)))) + 0xC0)));
      func_8023B094(D_8006A4FC);
      temp_a0 = *((u8 *) (((s8 *) (*((s32 **) (((s8 *) (&D_8007AFF8)) + 0)))) + 0x3B));
      temp_f20 = *((f32 *) (((s8 *) (*((s32 **) (((s8 *) (&D_8007AFF8)) + 0)))) + 0x6C));
      if ((temp_a0 >= 2U) && (temp_a0 != 0x15))
      {
        D_8007B250 = func_80272214(*((f32 *) 0x215440));
        if ((func_8028DD98(*((u8 *) (((s8 *) (*((s32 **) (((s8 *) (&D_8007AFF8)) + 0)))) + 0x3B)), temp_f20) & 0xFF) == 1)
        {
          if ((*((s8 *) (((s8 *) (*((s32 **) (((s8 *) (&D_8007AFF8)) + 0)))) + 0x14))) <= 0)
          {
            *((s8 *) (((s8 *) (*((s32 **) (((s8 *) (&D_8007AFF8)) + 0)))) + 0x14)) = 0x1E;
            func_80270090(6);
          }
        }
        if (((u32) ((*((u16 *) (((s8 *) (*((s32 **) (((s8 *) (&D_8007AFF8)) + 0)))) + 0x92))) - 1)) < 2U)
        {
          temp_f0 = func_80272260();
          var_f2 = temp_f0;
          if (temp_f0 < 0.0f)
          {
            var_f2 += *((f32 *) 0x215444);
          }
          temp_f0_2 = *((f32 *) 0x215448);
          if (temp_f0_2 < var_f2)
          {
            var_f2 -= temp_f0_2;
          }
          if (((*((f32 *) 0x21544C)) < var_f2) && (var_f2 < (*((f32 *) 0x215450))))
          {
            *((s8 *) (((s8 *) (*((s32 **) (((s8 *) (&D_8007AFF8)) + 0)))) + 0x5C)) = (s8) ((s32) (((f32) (*((s8 *) (((s8 *) (*((s32 **) (((s8 *) (&D_8007AFF8)) + 0)))) + 0x5C)))) * (*((f32 *) 0x215454))));
          }
          func_80270E0C((f32) (*((s8 *) (((s8 *) (*((s32 **) (((s8 *) (&D_8007AFF8)) + 0)))) + 0x5C))));
        }
        else
        {
          temp_a0_2 = *((s8 *) (((s8 *) (*((s32 **) (((s8 *) (&D_8007AFF8)) + 0)))) + 0x5C));
          *((f32 *) (((s8 *) (*((s32 **) (((s8 *) (&D_8007AFF8)) + 0)))) + 0xD0)) = *((f32 *) ((f32 *) 0x215458));
          if (temp_a0_2 != 0)
          {
            temp_f20_2 = (f32) fabs((f64) temp_a0_2);
            if (temp_f20_2 < func_802712B0(*((f32 *) (((s8 *) D_8006A4FC) + 0x1C)), (f32) (*((u16 *) (((s8 *) (*((s32 **) (((s8 *) (&D_8007AFF8)) + 0)))) + 0x2C)))))
            {
              func_80270E0C((f32) (*((s8 *) (((s8 *) (*((s32 **) ((s8 *) (&D_8007AFF8))))) + 0x5C))));
              if ((*((u16 *) (((s8 *) (*((s32 **) ((s8 *) (&D_8007AFF8))))) + 0x96))) == 1)
              {
                *((f32 *) (((s8 *) (*((s32 **) ((s8 *) (&D_8007AFF8))))) + 0xD0)) = (f32) (*((f32 *) 0x21545C));
              }
              else
              {
                *((f32 *) (((s8 *) (*((s32 **) ((s8 *) (&D_8007AFF8))))) + 0xD0)) = 0;
              }
            }
          }
        }
        temp_v0_2 = D_8007AFF8;
        func_8028E3E8(*((f32 *) (((s8 *) temp_v0_2) + 0xC8)), *((f32 *) (((s8 *) temp_v0_2) + 0xCC)), *((s32 *) (((s8 *) temp_v0_2) + 0xD0)), 0.9f);
        *((f32 *) (((s8 *) D_8007AFF8) + 0xC0)) = (f32) (*((f32 *) (((s8 *) D_8006A4FC) + 0x1C)));
      }
      temp_v1 = *((u8 *) (((s8 *) (*((s32 **) (((s8 *) (&D_8007AFF8)) + 0)))) + 0x3B));
      if (temp_v1 < 0x16U)
      {
        return *((s32 *) ((temp_v1 * 4) + (&jtbl_215460)));
      }
      var_f2 = (*((f32 *) 0x2154D8)) + (*((f32 *) (((s8 *) (*((s32 **) (((s8 *) (&D_8007AFF8)) + 0)))) + 0x84)));
      if (var_f2 < 0.0f)
      {
        var_f2 += *((f32 *) 0x2154DC);
      }
      temp_f0_3 = *((f32 *) 0x2154E0);
      if (temp_f0_3 < var_f2)
      {
        var_f2 -= temp_f0_3;
      }
      *((f32 *) (((s8 *) D_8006A4FC) + 0x1C)) = var_f2;
      var_v0 = func_8023B094(D_8006A4FC);
      return var_v0;
    }
  }
  else
  {
    var_v0 = -0x41;
  }
  return var_v0;
}

