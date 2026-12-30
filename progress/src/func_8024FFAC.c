s32 send_nearby_actors_to_node(void *, f32);
extern s32 gFallingObjectState;
void func_8024FFAC(void *arg0)
{
  f32 temp_fv1;
  void *temp_s0;
  void *temp_s1;
  temp_s0 = *((void **) (((char *) arg0) + 8));
  temp_s1 = *((void **) (((char *) temp_s0) + 0x6C));
  if (gFallingObjectState != 0)
  {
    send_nearby_actors_to_node(temp_s0, 90000.0f);
    temp_fv1 = *((f32 *) (((char *) temp_s0) + 0x1C));
    if (temp_fv1 < ((*((f32 *) (((char *) temp_s1) + 4))) + (*((f32 *) 0x203198))))
    {
      *((f32 *) (((char *) temp_s0) + 0x1C)) = (f32) (temp_fv1 + (gFrameDelta * (*((f32 *) 0x20319C))));
    }
  }
  else
  {
    *((f32 *) (((char *) temp_s1) + 4)) = (f32) (*((f32 *) (((char *) temp_s0) + 0x1C)));
  }
}


