extern unsigned short D_80075F48;
s32 func_80108AAC();
s32 func_80109318();
s32 func_8022B090();
s32 func_8022B588();
s32 func_8023DF7C();
s32 func_8026413C();
s32 func_80268AF8();
s32 func_80268ED8();
s32 func_8026E1F0();
s32 func_8026E26C();
s32 func_802A376C();
extern s32 D_20B410;
extern char D_80030610[];
extern s32 D_80074BB0;
extern char D_80074C50[];
extern char D_80075518[];
extern u16 D_80075534;
extern char D_8007558C[];
extern char D_80075F20[];
extern char D_8007DC30[];
s32 func_80260888(s32 arg0)
{
  u8 *__base_D_80030610;
  u8 *__repair_phase___base_D_80030610;
  s32 __index_D_80030610;
  char *var_a0;
  char *var_a0_2;
  s32 temp_s2;
  s32 var_s1;
  s32 var_s3;
  s32 var_v0;
  s32 var_v1;
  s32 var_v1_3;
  void *var_v1_2;
  __base_D_80030610 = 0;
  var_s1 = 0;
  func_8022B588(D_8007DC30);
  var_s3 = 0;
  func_8022B090();
  var_v0 = 0;
  if (!(D_80075534 & 4))
  {
    var_v1 = 0;
    var_a0 = D_80074C50;
    loop_2:
    var_v1 += 1;

    if ((*((s32 *) (((char *) var_a0) + 4))) == arg0)
    {
      func_8026E1F0(*((s32 *) (((char *) var_a0) + 0)));
      if (D_80074BB0 < 0x10)
      {
        __repair_phase___base_D_80030610 = D_80030610;
        do
        {
          __index_D_80030610 = D_80074BB0 * 2;
        }
        while (0);
        var_v1_2 = __repair_phase___base_D_80030610 + __index_D_80030610;
      }
      else
      {
        var_v1_2 = ((D_80074BB0 - 0x10) * 2) + D_80030610;
      }
      *((u8 *) (((char *) var_v1_2) + 1)) += 1;
    }
    else
    {
      var_a0 += 8;
      if (var_v1 < 0x14)
      {
        goto loop_2;
      }
    }
    D_80075F48 = (u16) (D_80075F48 + 1);
    temp_s2 = func_80268AF8(3);
    var_v1_3 = 0;
    var_a0_2 = &D_20B410;
    do
    {
      if (((s32) D_80075F48) >= (*((s32 *) var_a0_2)))
      {
        var_s1 = var_v1_3 + 1;
      }
      var_v1_3 += 1;
      var_a0_2 += 4;
    }
    while (var_v1_3 < ((unsigned int) 0xA));
    func_80268ED8(3, var_s1 * 0x3E8);
    if (temp_s2 != func_80268AF8(3))
    {
      func_80109318(0xDA, D_8007558C, 0);
      func_8026413C(1);
      func_8023DF7C(D_8007558C - 0x24, D_80075518, 0x8F, 0xA, 0, 2);
      var_s3 = 1;
      __index_D_80030610 = 0x6F;
    }
    else
    {
      func_80109318(0xD9, D_8007558C, 0);
      func_8026413C(0);
      func_8023DF7C(D_8007558C - 0x24, D_80075518, 0x39, 0xA, 0, 2);
      __index_D_80030610 = 0x71;
    }
    do
    {
      func_80108AAC(__index_D_80030610, 0x3F, 0x7FFF);
      func_802A376C(var_s3);
    }
    while (0);
    func_8026E26C(9);
    var_v0 = var_s3;
    if (var_s1 >= 2)
    {
      func_8026E26C(0x16);
      var_v0 = var_s3;
    }
  }
  return (s32) __repair_phase___base_D_80030610;
}

