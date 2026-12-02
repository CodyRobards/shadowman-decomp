#define F_20E1A8 (*(f32 *)0x0020E1A8)
#define F_20E1AC (*(f32 *)0x0020E1AC)
#define F_20E1B0 (*(f32 *)0x0020E1B0)
#define F_20E1B4 (*(f32 *)0x0020E1B4)
#define F_20E1B8 (*(f32 *)0x0020E1B8)
#define F_20E1BC (*(f32 *)0x0020E1BC)
#define F_20E1C0 (*(f32 *)0x0020E1C0)
typedef struct 
{
  s32 a;
  s32 b;
  s32 c;
} V3;
typedef struct 
{
  s32 count;
  s32 index;
  char pad8[4];
  f32 timer;
} State;
extern s32 D_80075568;
extern u8 D_80052770[];
extern s32 func_80109318(s32, void *, s32);
extern f32 func_8023B800(V3 *, V3 *, s32);
typedef struct 
{
  unsigned char pad_0[24];
  float field_18;
  unsigned char pad_1C[4];
  float field_20;
  int field_24;
  float field_28;
  int field_2C;
} __repair_record_obj;
void func_80268678(void *arg0)
{
  s32 *__base_D_80075568;
  void *obj;
  State *state;
  f32 step;
  s32 i;
  V3 to;
  V3 from;
  obj = *((void **) (((char *) arg0) + 8));
  state = *((State **) (((char *) obj) + 0x6c));
  if (state->count != 0)
  {
    f32 step_arm;
    if (state->timer == 0.0f)
    {
      if ((*((s16 *) (((char *) arg0) + 0x14))) == 0x211) {
          func_80109318((0x1d1), ((char *) obj) + 0x24, 0);
      } else {
          func_80109318((0x12e), ((char *) obj) + 0x24, 0);
      }
    }
    step_arm = ((f32) (*((s32 *) (((char *) D_80052770) + 4)))) * F_20E1A8;
    state->count--;
    state->timer += step_arm;
    ((__repair_record_obj *) obj)->field_28 -= step_arm;
  }
  else
  {
    to.a = ((__repair_record_obj *) obj)->field_24;
    to.b = 0;
    {
      void *__fence_obj;
      __repair_rows:
      {
        __fence_obj = obj;
      }

      if (0)
      {
        goto __repair_rows;
      }
      to.c = ((__repair_record_obj *) __fence_obj)->field_2C;
    }
    __base_D_80075568 = &D_80075568;
    from.a = *((s32 *) (((char *) __base_D_80075568) + 0x24));
    from.b = 0;
    from.c = *((s32 *) (((char *) __base_D_80075568) + 0x2c));
    if ((F_20E1AC < func_8023B800(&from, &to, to.a)) && (state->timer > 0.0f))
    {
      step = ((f32) (*((s32 *) (((char *) D_80052770) + 4)))) * F_20E1B0;
      state->timer -= step;
      ((__repair_record_obj *) obj)->field_28 += step;
    }
  }
  if (state->index > 0)
  {
    ((__repair_record_obj *) obj)->field_18 += F_20E1B4;
    ((__repair_record_obj *) obj)->field_20 += F_20E1B8;
  }
  else
  {
    ((__repair_record_obj *) obj)->field_18 -= F_20E1BC;
    ((__repair_record_obj *) obj)->field_20 -= F_20E1C0;
  }
  i = state->index;
  state->index = i + 1;
  if ((i + 1) >= 0x11)
  {
    state->index = i - 0x1f;
  }
}

