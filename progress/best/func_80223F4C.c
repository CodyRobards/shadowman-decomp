#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

s32 func_8011365C();
s32 func_8021D4C0();
void *func_8021E344();
s32 func_8021E37C();
s32 func_8021E3BC();
s32 func_802228F0();
s32 func_802234F4();
s32 func_802245B8();
s32 func_80224820();
s32 func_802250C4();
s32 func_80225910();
s32 func_802259B0();
s32 func_80225A50();
s32 func_802387D8();
extern s32 D_8002C0F0;
extern void *D_8005387C;
extern void *D_80056998;
extern void *D_800569A4;
extern s32 D_8005EA2C;

typedef struct {
    char pad0[0x64];
    void *m64;
} Rec_func_80223F4C_arg0;
typedef struct {
    char pad0[0x14];
    s32 m14;
    char pad18[0x18];
    u16 m30;
    u16 m32;
    char pad34[0x8];
    s32 m3C;
    u16 m40;
    u16 m42;
    u16 m44;
    u16 m46;
    u16 m48;
    u16 m4A;
} Rec_func_80223F4C_temp_s1;
typedef struct {
    s32 m0;
    void *m4;
} Rec_func_80223F4C_D_8005387C;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_80223F4C_temp_v0_5;
typedef struct {
    s32 m0;
    void *m4;
} Rec_func_80223F4C_temp_t0;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_80223F4C_temp_v0_7;
typedef struct {
    s32 m0;
    void *m4;
} Rec_func_80223F4C_temp_t0_2;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_80223F4C_temp_v0_9;

void func_80223F4C(void *arg0, s32 arg1) {
  char sp20[0x40];
  s32 temp_v0;
  s32 temp_v0_2;
  s32 var_s0;
  s32 var_s2;
  s32 var_s3;
  void *temp_t0;
  void *temp_s1;
  void *temp_v0_5;
  void *temp_v0_7;
  
  temp_s1 = (((Rec_func_80223F4C_arg0 *) arg0)->m64);
  var_s0 = arg1;
  if (D_8002C0F0 & 4)
  {
    if ((((Rec_func_80223F4C_temp_s1 *) temp_s1)->m3C) & 0x7F)
    {
      do { do { do { func_802245B8(arg0, temp_s1); } while (0); } while (0); } while (0);
      return;
    }
    if (var_s0 & 0xFF)
    {
      temp_v0 = func_80224820(temp_s1, 0, (((Rec_func_80223F4C_temp_s1 *) temp_s1)->m32));
      if (temp_v0 != 0)
      {
        if (temp_v0 == 1)
        {
          var_s0 = 0;
        }
        goto block_7;
      }
    }
    else
    {
      block_7:
      var_s3 = (((Rec_func_80223F4C_temp_s1 *) temp_s1)->m14);
      temp_v0_2 = func_802250C4(arg0, temp_s1, var_s3, (((Rec_func_80223F4C_temp_s1 *) temp_s1)->m30), (s32) (s16) (((Rec_func_80223F4C_temp_s1 *) temp_s1)->m3C), var_s0 & 0xFF);
      if ((temp_v0_2 != 0) && (var_s2 = func_8021E37C(temp_v0_2), (var_s2 != 0)))
      {
        if ((u16) (((Rec_func_80223F4C_temp_s1 *) temp_s1)->m3C) & 8)
        {
          func_802387D8(arg0);
        }
        if (func_802228F0(D_8005EA2C + 0x3C, sp20) != 0)
        {
          temp_v0 = func_8021D4C0();
          if (temp_v0 == 0)
          {
            func_8021E3BC(var_s2);
            return;
          }
          do { func_8011365C(sp20, temp_v0); } while (0);
          if (((((Rec_func_80223F4C_temp_s1 *) temp_s1)->m40)) != 0)
          {
            temp_v0_5 = func_8021E344(((((Rec_func_80223F4C_temp_s1 *) temp_s1)->m40)));
            if (temp_v0_5 != NULL)
            {
              do { func_80225910(0x3F); } while (0);
              (((Rec_func_80223F4C_D_8005387C *) D_8005387C)->m0) = 0xDE000000;
              (((Rec_func_80223F4C_D_8005387C *) D_8005387C)->m4) = temp_v0_5;
              (((Rec_func_80223F4C_temp_v0_5 *) temp_v0_5)->m0) = 0xDA380000;
              (((Rec_func_80223F4C_temp_v0_5 *) temp_v0_5)->m4) = temp_v0;
              D_8005387C += 8;
              var_s2 = func_802234F4(temp_v0_5 + 8, var_s2, temp_s1, var_s3, (s32) (((Rec_func_80223F4C_temp_s1 *) temp_s1)->m46), 0, 1);
              var_s3 += (((Rec_func_80223F4C_temp_s1 *) temp_s1)->m46) * 0x12;
              goto block_17;
            }
          }
          else
          {
            block_17:
            if (((((Rec_func_80223F4C_temp_s1 *) temp_s1)->m42)) != 0)
            {
              temp_v0_7 = func_8021E344(((((Rec_func_80223F4C_temp_s1 *) temp_s1)->m42)));
              if (temp_v0_7 != NULL)
              {
                func_802259B0(0x3F);
                temp_t0 = D_80056998;
                D_80056998 += 8;
                (((Rec_func_80223F4C_temp_t0 *) temp_t0)->m0) = 0xDE000000;
                (((Rec_func_80223F4C_temp_t0 *) temp_t0)->m4) = temp_v0_7;
                (((Rec_func_80223F4C_temp_v0_7 *) temp_v0_7)->m0) = 0xDA380000;
                (((Rec_func_80223F4C_temp_v0_7 *) temp_v0_7)->m4) = temp_v0;
                var_s2 = func_802234F4(temp_v0_7 + 8, var_s2, temp_s1, var_s3, (s32) (((Rec_func_80223F4C_temp_s1 *) temp_s1)->m48), 1, 1);
                var_s3 += (((Rec_func_80223F4C_temp_s1 *) temp_s1)->m48) * 0x12;
                goto block_20;
              }
            }
            else
            {
              block_20:
              if (((((Rec_func_80223F4C_temp_s1 *) temp_s1)->m44)) != 0)
              {
                temp_v0_7 = func_8021E344(((((Rec_func_80223F4C_temp_s1 *) temp_s1)->m44)));
                if (temp_v0_7 != NULL)
                {
                  func_80225A50(0x3F);
                  temp_t0 = D_800569A4;
                  D_800569A4 += 8;
                  (((Rec_func_80223F4C_temp_t0_2 *) temp_t0)->m0) = 0xDE000000;
                  (((Rec_func_80223F4C_temp_t0_2 *) temp_t0)->m4) = temp_v0_7;
                  (((Rec_func_80223F4C_temp_v0_9 *) temp_v0_7)->m0) = 0xDA380000;
                  (((Rec_func_80223F4C_temp_v0_9 *) temp_v0_7)->m4) = temp_v0;
                  func_802234F4(temp_v0_7 + 8, var_s2, temp_s1, var_s3, (s32) (((Rec_func_80223F4C_temp_s1 *) temp_s1)->m4A), 2, 1);
                }
              }
            }
          }
        }
      }
    }
  }
}

