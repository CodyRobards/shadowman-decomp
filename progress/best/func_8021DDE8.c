extern s32 D_8002C114;
extern s32 D_8002C11C;
extern s32 D_8002C240;
extern void *D_80053878;
extern void *D_8005387C;
extern void *D_80053880;
extern void *D_80053884;
extern s32 D_80053910;
extern void *D_80056998;
extern void *D_8005699C;
extern void *D_800569A0;
extern void *D_800569A4;
extern void *D_800569A8;
extern s32 D_800591E0;
typedef struct 
{
  s32 m0;
  s32 m4;
  s32 m8;
  char padC[0x4];
  s32 m10;
  char pad14[0x4];
  s32 m18;
} Rec_func_8021DDE8_temp_a2;
typedef struct 
{
  char pad0[0x4];
  s32 m4;
} Rec_func_8021DDE8_temp_t1;
typedef struct 
{
  char pad0[0x4];
  s32 m4;
} Rec_func_8021DDE8_temp_a0;
typedef struct 
{
  char pad0[0x4];
  s32 m4;
} Rec_func_8021DDE8_temp_a1;
typedef struct 
{
  s32 m0;
  s32 m4;
  s32 m8;
  char padC[0x4];
  s32 m10;
} Rec_func_8021DDE8_temp_t5;
typedef struct 
{
  char pad0[0x4];
  s32 m4;
} Rec_func_8021DDE8_temp_t0;
typedef struct 
{
  char pad0[0x4];
  s32 m4;
} Rec_func_8021DDE8_temp_a3;
typedef struct 
{
  s32 m0;
  s32 m4;
} Rec_func_8021DDE8_temp_v1;
typedef struct 
{
  s32 m0;
  s32 m4;
} Rec_func_8021DDE8_temp_a1_2;
typedef struct 
{
  char pad0[0x8];
  s32 m8;
} Rec_func_8021DDE8_D_800569A4;
typedef struct 
{
  char pad0[0x4];
  s32 m4;
} Rec_func_8021DDE8_temp_a3_2;
void func_8021DDE8(void)
{
  s32 temp_v0;
  s32 var_v1;
  s32 var_v1_2;
  void *temp_a0;
  void *temp_a1;
  
  void *temp_a2;
  void *temp_a3;
  void *temp_a3_2;
  void *temp_t0;
  void *temp_t1;
  void *temp_t5;
  void *temp_v0_2;
  void *temp_v1;
  s32 temp;
  void *temp2;
  s32 temp3;
  s32 temp4;
  temp3 = D_8002C240 * 0x1888;
  temp = temp3;
  temp_v0 = temp;
  temp_a2 = temp_v0 + (&D_80053910);
  D_80053878 = temp_a2 + 0x1000;
  temp4 = temp_v0 + 0x1000;
  temp_t5 = temp4 + (&D_80053910);
  D_80053880 = temp_a2;
  D_8005699C = temp_t5;
  temp2 = temp_t5 + 0x400;
  D_80053884 = temp2;
  temp_v0_2 = temp_v0 + ((&D_80053910) + 0x1400);
  D_800569A4 = temp_v0_2;
  D_800569A8 = temp_v0_2;
  temp_t1 = temp_a2 + 8;
  D_800569A0 = temp_v0_2 + 0x400;
  temp_a0 = temp_a2 + 0x10;
  temp_a1 = temp_a2 + 0x18;
  D_8005387C = temp_a2;
  D_8005387C = temp_t1;
  ((Rec_func_8021DDE8_temp_a2 *) temp_a2)->m0 = 0xDB060000;
  D_8005387C = temp_a0;
  D_8005387C = temp_a1;
  D_8005387C = temp_a2 + 0x20;
  temp_t0 = temp_t5 + 8;
  ((Rec_func_8021DDE8_temp_a2 *) temp_a2)->m4 = (unsigned int) 0;
  D_80056998 = temp_t5;
  ((Rec_func_8021DDE8_temp_a2 *) temp_a2)->m8 = 0xDB060004;
  temp_a3 = temp_t5 + 0x10;
  D_80056998 = temp_t0;
  D_80056998 = temp_a3;
  ((Rec_func_8021DDE8_temp_t1 *) temp_t1)->m4 = (s32) (*((s32 *) ((D_8002C240 * 4) + (&D_8002C114))));
  ((Rec_func_8021DDE8_temp_a2 *) temp_a2)->m10 = 0xDB060008;
  ((Rec_func_8021DDE8_temp_a0 *) temp_a0)->m4 = (s32) D_8002C11C;
  ((Rec_func_8021DDE8_temp_a2 *) temp_a2)->m18 = 0xE7000000;
  ((Rec_func_8021DDE8_temp_a1 *) temp_a1)->m4 = 0;
  ((Rec_func_8021DDE8_temp_t5 *) temp_t5)->m0 = 0xE7000000;
  ((Rec_func_8021DDE8_temp_t5 *) temp_t5)->m4 = 0;
  ((Rec_func_8021DDE8_temp_t5 *) temp_t5)->m8 = 0xE3001001;
  ((Rec_func_8021DDE8_temp_t0 *) temp_t0)->m4 = 0;
  if (D_800591E0 & 0x40)
  {
    var_v1 = 0x504A50;
  }
  else
  {
    var_v1 = 0x504240;
  }
  D_80056998 = temp_t5 + 0x18;
  ((Rec_func_8021DDE8_temp_t5 *) temp_t5)->m10 = 0xE200001C;
  ((Rec_func_8021DDE8_temp_a3 *) temp_a3)->m4 = var_v1;
  temp_v1 = D_80056998;
  temp_a0 = D_800569A4;
  temp_a3_2 = D_800569A4 + 8;
  D_80056998 += 8;
  ((Rec_func_8021DDE8_temp_v1 *) temp_v1)->m4 = 0x80;
  ((Rec_func_8021DDE8_temp_v1 *) temp_v1)->m0 = 0xE3001801;
  D_800569A4 = temp_a3_2;
  ((Rec_func_8021DDE8_temp_a1_2 *) temp_a0)->m0 = 0xE7000000;
  ((Rec_func_8021DDE8_temp_a1_2 *) temp_a0)->m4 = 0;
  if (D_800591E0 & 0x40)
  {
    var_v1_2 = 0x553078;
  }
  else
  {
    var_v1_2 = 0x553048;
  }
  D_800569A4 = temp_a3_2 + 8;
  ((Rec_func_8021DDE8_D_800569A4 *) D_800569A4)->m8 = 0xE200001C;
  ((Rec_func_8021DDE8_temp_a3_2 *) temp_a3_2)->m4 = var_v1_2;
}

