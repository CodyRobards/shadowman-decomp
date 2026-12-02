extern float D_8002D414;
extern float D_8002D410;
extern float D_8002D418;
extern float D_8002D41C;
extern int D_80052774;
s32 func_8023E724();
extern s32 D_8002D420;
extern f32 D_80044E94;
extern char D_80052770[];
extern f32 D_8005E6E8;
extern s32 D_80072BD0;
extern f32 D_80074BC0;
extern f32 D_800754F0;
extern char D_80075518[];
extern char D_80075568[];
inline static float inline_fn(f32 arg0, f32 arg1)
{
  return arg0 * arg1;
}

void func_802CC720(f32 arg0)
{
  f32 __repair_fzero = 0.0f;
  s32 *hoist_D_80075568;
  union 
  {
    unsigned char bytes[28];
    struct 
    {
      f32 value;
    } view_sp10;
    struct 
    {
      unsigned char pad[4];
      f32 value;
    } view_sp14;
    struct 
    {
      unsigned char pad[8];
      f32 value;
    } view_sp18;
    struct 
    {
      unsigned char pad[16];
      s32 value;
    } view_sp20;
    struct 
    {
      unsigned char pad[20];
      f32 value;
    } view_sp24;
  } m2c_initial_frame;
  f32 temp_fv0;
  f32 temp_fv0_2;
  s32 var_v1;
  if (D_8002D420 & 4)
  {
    hoist_D_80075568 = D_80075568; temp_fv0 = D_80044E94 + inline_fn(inline_fn(inline_fn(sqrtf((inline_fn(*((f32 *) (((char *) hoist_D_80075568) + 0xC)), *((f32 *) (((char *) hoist_D_80075568) + 0xC))) + inline_fn(*((f32 *) (((char *) hoist_D_80075568) + 0x10)), *((f32 *) (((char *) hoist_D_80075568) + 0x10)))) + inline_fn(*((f32 *) (((char *) hoist_D_80075568) + 0x14)), *((f32 *) (((char *) hoist_D_80075568) + 0x14)))), D_80074BC0), arg0), D_8002D414);
    *((f32 *) (((char *) hoist_D_80075568) + 0x1C)) -= inline_fn(inline_fn(D_80074BC0, inline_fn(arg0, *((f32 *) 0x218718))), D_8002D410); D_80044E94 = temp_fv0;
  }
  if (D_8002D420 & 8)
  {
    hoist_D_80075568 = D_80075568; temp_fv0_2 = D_80044E94 - inline_fn(inline_fn(inline_fn(sqrtf((inline_fn(*((f32 *) (((char *) hoist_D_80075568) + 0xC)), *((f32 *) (((char *) hoist_D_80075568) + 0xC))) + inline_fn(*((f32 *) (((char *) hoist_D_80075568) + 0x10)), *((f32 *) (((char *) hoist_D_80075568) + 0x10)))) + inline_fn(*((f32 *) (((char *) hoist_D_80075568) + 0x14)), *((f32 *) (((char *) hoist_D_80075568) + 0x14)))), D_80074BC0), arg0), D_8002D414);
    *((f32 *) (((char *) hoist_D_80075568) + 0x1C)) += inline_fn(inline_fn(D_80074BC0, inline_fn(arg0, *((f32 *) 0x21871C))), D_8002D414); D_80044E94 = temp_fv0_2;
  }
  if (D_8002D420 & 1)
  {
    hoist_D_80075568 = D_80075568; D_800754F0 = (D_8005E6E8 - (*((f32 *) (((char *) hoist_D_80075568) + 0x28)))) + (*((f32 *) 0x218720)); m2c_initial_frame.view_sp18.value = __repair_fzero; m2c_initial_frame.view_sp14.value = __repair_fzero; m2c_initial_frame.view_sp10.value = __repair_fzero;
    func_8023E724(D_80075518, D_80072BD0, &m2c_initial_frame.view_sp10.value, &m2c_initial_frame.view_sp20.value);
    if (m2c_initial_frame.view_sp24.value < (D_8005E6E8 - (*((f32 *) 0x218724))))
    {
      if ((*((f32 *) (((char *) hoist_D_80075568) + 0x18))) < (*((f32 *) 0x218728)))
      {
        *((f32 *) (((char *) hoist_D_80075568) + 0x18)) += inline_fn(inline_fn(D_80074BC0, inline_fn(arg0, *((f32 *) 0x21872C))), D_8002D418);
      }
    }
  }
  if ((D_8002D420 & 2) && ((*((f32 *) 0x218730)) < (*((f32 *) (((char *) hoist_D_80075568) + 0x18)))))
  {
    *((f32 *) (((char *) hoist_D_80075568) + 0x18)) -= inline_fn(inline_fn(D_80074BC0, inline_fn(arg0, *((f32 *) 0x218734))), D_8002D41C);
  }
  var_v1 = 0;
  if (D_80052774 > 0)
  {
    do
    {
      var_v1 += 1; D_80044E94 -= inline_fn(D_80044E94, *((f32 *) 0x218738));
    }
    while (var_v1 < D_80052774);
  }
}

