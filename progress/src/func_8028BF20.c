f32 yaw_between_points(void *, void *);
s32 set_actor_state(s32);
extern void *gBody;
extern u8 gCamera[];
extern void *gActor;
int func_8028BF20(void)
{
  u8 *__base_D_80075568;
  void **__base_D_8006A4FC;
  f32 temp_fv0f;
  if (!((*((f32 *) (((char *) gActor) + 0xC0))) > 0.0f))
  {
    __base_D_80075568 = gCamera;
    temp_fv0f = (*((f32 *) (((char *) gActor) + 0x84)));
    temp_fv0f -= ((*((f32 *) (((char *) __base_D_80075568) + 0x1C))));
    if (((temp_fv0f < (*((f32 *) 0x215328))) && ((*((f32 *) 0x21532C)) < temp_fv0f)) && ((fabsf((*((f32 *) (((char *) (*(__base_D_8006A4FC = &gBody))) + 0x24))) - (*((f32 *) (((char *) __base_D_80075568) + 0x24)))) + fabsf((*((f32 *) (((char *) (*__base_D_8006A4FC)) + 0x2C))) - (*((f32 *) (((char *) __base_D_80075568) + 0x2C))))) < (*((f32 *) 0x215330))))
    {
      *((f32 *) (((char *) (*__base_D_8006A4FC)) + 0x1C)) = yaw_between_points((*__base_D_8006A4FC) + 0x24, __base_D_80075568 + 0x24);
      set_actor_state(0x15);
    }
  }
}


