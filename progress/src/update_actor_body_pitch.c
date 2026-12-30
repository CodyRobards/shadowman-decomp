s32 randomNext();
f32 cast_downward_ray_from_body(f32, u8);
extern void *gBody;
extern f32 gCameraPosY;
extern void *gActor;
void update_actor_body_pitch(void)
{
  s16 counter;
  f32 x;
  f32 y;
  counter = *((u16 *) (((char *) gActor) + 0xa4));
  *((u16 *) (((char *) gActor) + 0xa4)) = counter - 1;
  if (((s16) counter) < 0)
  {
    x = *((f32 *) 0x2146c0);
    y = cast_downward_ray_from_body(x, *((u8 *) (((char *) gActor) + 0x3b)));
    if ((y != (*((f32 *) 0x2146c4))) && (y < x))
    {
      *((f32 *) (((char *) gActor) + 0xbc)) = *((f32 *) 0x2146c8);
      *((u16 *) (((char *) gActor) + 0xa4)) = (randomNext() % 20) + 0x14;
    }
    else
    {
      *((u16 *) (((char *) gActor) + 0xa4)) = (randomNext() % 20) + 0x14;
      if ((*((f32 *) (((char *) gBody) + 0x28))) > gCameraPosY)
      {
        *((f32 *) (((char *) gActor) + 0xbc)) = *((f32 *) 0x2146cc);
      }
      else
      {
        *((f32 *) (((char *) gActor) + 0xbc)) = *((f32 *) 0x2146d0);
      }
    }
  }
  *((f32 *) (((char *) gBody) + 0x10)) = *((f32 *) (((char *) gActor) + 0xbc));
}

