f32 yaw_between_points(void *, void *);
s32 set_actor_state(s32);
extern void *gBody;
extern u8 gCamera[];
extern void *gActor;
/**
 * Faces the current actor toward the camera when close (dispatched through a table): if the float at
 * gActor+0xC0 is not above 0, the difference between the float at gActor+0x84 and the one at
 * gCamera+0x1C lies strictly between the constants at 0x21532C and 0x215328, and the Manhattan XZ
 * distance between the body position (gBody+0x24/+0x2C) and the camera position is below the constant
 * at 0x215330, it sets the body yaw at gBody+0x1C to yaw_between_points(body position, camera
 * position) and calls set_actor_state(0x15).
 */
int face_actor_toward_camera(void)
{
  u8 *cameraBase;
  void **bodySlot;
  f32 fieldDifference;
  if (!((*((f32 *) (((char *) gActor) + 0xC0))) > 0.0f))
  {
    cameraBase = gCamera;
    fieldDifference = (*((f32 *) (((char *) gActor) + 0x84)));
    fieldDifference -= ((*((f32 *) (((char *) cameraBase) + 0x1C))));
    if (((fieldDifference < (*((f32 *) 0x215328))) && ((*((f32 *) 0x21532C)) < fieldDifference)) && ((fabsf((*((f32 *) (((char *) (*(bodySlot = &gBody))) + 0x24))) - (*((f32 *) (((char *) cameraBase) + 0x24)))) + fabsf((*((f32 *) (((char *) (*bodySlot)) + 0x2C))) - (*((f32 *) (((char *) cameraBase) + 0x2C))))) < (*((f32 *) 0x215330))))
    {
      *((f32 *) (((char *) (*bodySlot)) + 0x1C)) = yaw_between_points((*bodySlot) + 0x24, cameraBase + 0x24);
      set_actor_state(0x15);
    }
  }
}


