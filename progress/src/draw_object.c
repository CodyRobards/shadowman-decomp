s8 *setMem(s8 *, s8, s32);
void project_and_draw_model(void *, s32);
void push_view_matrix(f32 *);
void pop_view_matrix(f32 *);
s32 multiply_3x4_matrices(s32, void *, s32);
s32 multiply_matrix(void *, s32 *, void *);
s32 anglesToMatrix(void *, void *);
s32 buildRotationMatrix(void *, s32 *);
void func_8025DD0C(s32, u8);
void apply_model_color(s32);
extern s32 gLoadedObject;
extern s32 gView;
void draw_object(void *arg0, s32 arg1, s32 arg2, s32 arg3)
{
  s32 sp10[4];
  s32 scratch[8];
  s32 sp40[12];
  s32 temp_v0;
  void *temp_a0;
  void *temp_a0_2;
  void *temp_s1;
  f32 scale;
  setMem(&sp40, 0, 0x30);
  if (((*((s32 *) (((char *) arg0) + 0x64))) != 0) && ((*((s32 *) (((char *) arg0) + 0x80))) != 0))
  {
    temp_a0 = arg0 + 0x18;
    if (arg1 & 2)
    {
      buildRotationMatrix(temp_a0, &sp10);
      ;
      multiply_matrix(arg0 + 0x34, &sp10, arg0 + 0x34);
    }
    else
    {
      anglesToMatrix(temp_a0, arg0 + 0x34);
    }
    temp_s1 = arg0 + 0x34;
    *((f32 *) (((char *) temp_s1) + 0x24)) = *((f32 *) (((char *) arg0) + 0x24));
    *((f32 *) (((char *) temp_s1) + 0x28)) = *((f32 *) (((char *) arg0) + 0x28));
    *((f32 *) (((char *) temp_s1) + 0x2C)) = *((f32 *) (((char *) arg0) + 0x2C));
    scale = *((f32 *) (((char *) arg0) + 0x30));
    *((f32 *) (((char *) arg0) + 0x34)) *= scale;
    *((f32 *) (((char *) temp_s1) + 0x4)) *= scale;
    *((f32 *) (((char *) temp_s1) + 0x8)) *= scale;
    *((f32 *) (((char *) temp_s1) + 0xC)) *= scale;
    *((f32 *) (((char *) temp_s1) + 0x10)) *= scale;
    *((f32 *) (((char *) temp_s1) + 0x14)) *= scale;
    *((f32 *) (((char *) temp_s1) + 0x18)) *= scale;
    *((f32 *) (((char *) temp_s1) + 0x1C)) *= scale;
    *((f32 *) (((char *) temp_s1) + 0x20)) *= scale;
    func_8025DD0C(*((s32 *) (((char *) arg0) + 0x64)), *((u8 *) (((char *) arg0) + 0x70)));
    if (arg1 & 4)
    {
      apply_model_color(*((s32 *) (((char *) arg0) + 0x64)));
    }
    if (arg3 > 0)
    {
      temp_v0 = (*((s32 *) (((char *) arg0) + 0x80))) + (arg3 * 0x10);
      *((s32 *) (((char *) arg0) + 0x80)) = temp_v0;
      gLoadedObject = temp_v0;
    }
    else
    {
      gLoadedObject = *((s32 *) (((char *) arg0) + 0x80));
    }
    push_view_matrix((f32 *) (gView + 0x3C));
    temp_a0_2 = (void *) (gView + 0x3C);
    multiply_3x4_matrices(gView + 0x3C, temp_s1, gView + 0x3C);
    project_and_draw_model(arg0, 1);
    pop_view_matrix((f32 *) (gView + 0x3C));
  }
}


