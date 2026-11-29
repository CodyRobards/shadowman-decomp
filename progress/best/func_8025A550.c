s32 func_80109918();
s32 func_80113AD0();
s32 func_8022E848(f32 *, f32 *, f32, s32, s32, s32, s32, s8 *);
f32 func_8022EBE8(f32);
f32 func_8022EC3C(f32);
s32 func_8025B6C0();
s32 func_802A1140(f32 *, f32 *, s32, f32, f32, s32, f32, s32, s32, s32, s32);
extern s32 *D_8002C1B0;
extern char D_8002E04C[];
extern char D_80036B9C[];
extern s32 D_80072C50;
extern char D_80072C70[];
extern s32 D_80074BB0;
extern s32 D_80074BF4;
extern u8 D_8007DB98;
void func_8025A550(void *arg0)
{
  int __repair_constant = 0xC8;
  f32 sp30;
  f32 sp34;
  f32 sp48;
  f32 sp38;
  f32 sp40;
  f32 sp44;
  volatile char sp50;
  s8 sp51;
  s8 sp52;
  s8 sp53;
  s8 sp54;
  s8 sp55;
  s8 sp56;
  s8 sp57;
  f32 sp58;
  f32 sp5C;
  f32 sp60;
  f32 sp78;
  f32 sp7C;
  f32 sp80;
  f32 sp88;
  f32 sp8C;
  f32 sp90;
  f32 sp98;
  f32 sp9C;
  f32 spA0;
  s8 spA8;
  s8 spA9;
  volatile unsigned char spAA;
  s8 spAB;
  s8 spAC;
  s8 spAD;
  s8 spAE;
  s8 spAF;
  s32 *var_s1;
  s32 *var_s3;
  f32 temp_fs0;
  f32 temp_fs0f;
  f32 temp_fs1;
  f32 var_fv0;
  char *var_s4;
  s32 temp_v1;
  s32 var_s7;
  u32 var_s5;
  void *temp_s2;
  if ((D_8007DB98 == 0) && ((func_8025B6C0(), (D_80074BF4 & 2) != 0)))
  {
    temp_s2 = *((void **) (((s8 *) arg0) + 8));
    temp_v1 = *((s32 *) (((s8 *) temp_s2) + 0x6C));
    switch (temp_v1)
    {
      case 1:
        sp30 = *((f32 *) (((s8 *) temp_s2) + 0x24));
        sp34 = *((f32 *) (((s8 *) temp_s2) + 0x28));
        sp38 = *((f32 *) (((s8 *) temp_s2) + 0x2C));
        D_8002C1B0 = (s32 *) D_80036B9C;
        sp34 += *((f32 *) 0x203934);
        sp40 = *((f32 *) (((s8 *) temp_s2) + 0x24));
        sp44 = *((f32 *) (((s8 *) temp_s2) + 0x28));
        sp48 = *((f32 *) (((s8 *) temp_s2) + 0x2C));
        sp50 = 0xFF;
        sp51 = 0xFF;
        sp52 = 0xFF;
        sp53 = 0xFF;
        sp54 = 0xFF;
        sp55 = 0xFF;
        sp56 = 0xFF;
        sp57 = 0;
        sp44 -= *((f32 *) 0x203938);
        func_8022E848(&sp40, &sp30, 8.0f, 0, 0x3C, 2, 0, &sp50);
        return;

      case 2:
        var_s7 = 0;
        if ((D_80074BB0 == 3) || (D_80074BB0 == 0x13))
      {
        var_s7 = 1;
      }
        var_s5 = 0;
        sp88 = *((f32 *) (((s8 *) temp_s2) + 0x24));
        sp8C = *((f32 *) (((s8 *) temp_s2) + 0x28));
        sp90 = *((f32 *) (((s8 *) temp_s2) + 0x2C));
        temp_fs1 = *((f32 *) 0x203940);
        D_8002C1B0 = (s32 *) D_80036B9C;
        sp8C += *((f32 *) 0x20393C);
        sp98 = *((f32 *) (((s8 *) temp_s2) + 0x24));
        sp9C = *((f32 *) (((s8 *) temp_s2) + 0x28));
        spA0 = *((f32 *) (((s8 *) temp_s2) + 0x2C));
        spA8 = 0xFF;
        spA9 = 0xFF;
        spAA = 0xFF;
        spAB = 0xFF;
        spAC = 0xFF;
        spAD = 0xFF;
        spAE = 0xFF;
        spAF = 0;
        sp9C -= *((f32 *) 0x203944);
        func_8022E848(&sp98, &sp88, 8.0f, 0, 0x3C, 2, 0, &spA8);
        var_s4 = &D_80072C50;
        var_s3 = (s32 *) D_80072C70;
        var_s1 = (s32 *) D_8002E04C;
        spA8 = __repair_constant;
        spAC = __repair_constant;
        spA9 = 0;
        spAA = 0xFF;
        spAB = 0;
        spAD = 0;
        spAE = 0xFF;
        spAF = 0x55;
        do
      {
        sp58 = (*((f32 *) (((s8 *) temp_s2) + 0x24))) + (*((f32 *) var_s1));
        do
        {
          sp5C = (*((f32 *) (((s8 *) temp_s2) + 0x28))) + (*((f32 *) (((s8 *) var_s1) + 4)));
          do
          {
            do
            {
              do
              {
                if (var_s7 & 0xFF)
                {
                  var_fv0 = (*((f32 *) (((s8 *) temp_s2) + 0x2C))) - (*((f32 *) (((s8 *) var_s1) + 8)));
                }
                else
                {
                  var_fv0 = (*((f32 *) (((s8 *) temp_s2) + 0x2C))) + (*((f32 *) (((s8 *) var_s1) + 8)));
                }
              }
              while (0);
            }
            while (0);
          }
          while (0);
          sp60 = var_fv0;
          if ((*((s32 *) var_s4)) == 0)
          {
            *((f32 *) var_s3) = sp58;
            *((f32 *) (((s8 *) var_s3) + 4)) = sp5C;
            *((f32 *) (((s8 *) var_s3) + 8)) = sp60;
            *((s32 *) var_s4) = func_80109918(var_s3, 0x7F, 0xE8);
          }
        }
        while (0);
        var_s4 += 4;
        D_8002C1B0 = (s32 *) D_80036B9C;
        func_8022E848((f32 *) (((s8 *) temp_s2) + 0x24), &sp58, func_8022EBE8(*((f32 *) 0x203948)) + (*((f32 *) 0x20394C)), 0, 0x3C, 2, 0, &spA8);
        var_s3 += 3;
        sp78 = func_8022EBE8(temp_fs1);
        sp7C = func_8022EC3C(*((f32 *) 0x203950));
        var_s1 += 3;
        sp80 = func_8022EBE8(temp_fs1);
        temp_fs0 = func_8022EC3C(*((f32 *) 0x203954)) + (*((f32 *) 0x203958));
        var_s5 += 1;
        temp_fs0f = func_8022EC3C(*((f32 *) 0x20395C)) + (*((f32 *) 0x203960));
        func_802A1140(&sp58, &sp78, 0x3F75C28F, temp_fs0, temp_fs0f, 0x1C, (f32) (func_80113AD0() % 3), 0xC8, 0, 0xFF, 0);
      }
      while (var_s5 < 5U);
        break;

    }

  }
}

