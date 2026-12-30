s32 set_actor_state(s32);
f32 get_actor_yaw_difference(void);
s32 get_body_yaw_minus_camera_yaw();
extern s32 gCameraMotion;
extern void *gActor;
extern volatile unsigned char jtbl_213E60;
/**
 * Tries to move the current actor into the requested state (the sole caller requests 0x17). While the
 * byte at actor+0x52 is counting down it decrements it and returns 0; actor states below 0x12 are
 * handed off through the jump table at jtbl_213E60 instead. Otherwise, if either active camera-motion
 * slot (indices at gCameraMotion+0/+2, entries of 0x38 bytes via the pointer at +0x30) has flag bit 2
 * and the actor's yaw difference to its target lies between the ROM floats at 0x213EA8 and 0x213EAC,
 * it sets the cooldown byte to 0x19, enters the requested state and returns 1.
 */
s32 try_enter_actor_state_when_facing_camera_motion(s32 requestedState)
{
  void *actor;
  f32 yawDifference;
  u16 secondSlotFlags;
  u16 firstSlotFlags;
  u8 cooldown;
  u8 actorState;
  secondSlotFlags = 0;
  firstSlotFlags = 0;
  if ((*((s16 *) (((char *) (&gCameraMotion)) + 0))) != (-1))
  {
    firstSlotFlags = *((u16 *) (((char *) (((*((s16 *) (((char *) (&gCameraMotion)) + 0))) * 0x38) + (*((s32 *) (((char *) (&gCameraMotion)) + 0x30))))) + 4));
  }
  if ((*((s16 *) (((char *) (&gCameraMotion)) + 2))) != (-1))
  {
    secondSlotFlags = *((u16 *) (((char *) (((*((s16 *) (((char *) (&gCameraMotion)) + 2))) * 0x38) + (*((s32 *) (((char *) (&gCameraMotion)) + 0x30))))) + 4));
  }
  actor = gActor;
  cooldown = (u8) (*((s8 *) (((char *) actor) + 0x52)));
  if ((*((s8 *) (((char *) gActor) + 0x52))) != 0)
  {
    actor = gActor;
    *((s8 *) (((char *) actor) + 0x52)) = (s8) (cooldown - 1);
    return 0;
  }
  actor = gActor;
  actorState = *((u8 *) (((char *) actor) + 0x3B));
  if (actorState < 0x12U)
  {
    goto *((void *) (*((u32 *) ((actorState * 4) + (&jtbl_213E60)))));
  }
  if (!((secondSlotFlags & 2) || (firstSlotFlags & 2)))
  {
    return 0;
  }
  yawDifference = get_actor_yaw_difference();
  if (((*((f32 *) 0x213EA8)) < yawDifference) && (yawDifference < (*((f32 *) 0x213EAC))))
  {
    get_body_yaw_minus_camera_yaw();
    actor = gActor;
    *((s8 *) (((char *) actor) + 0x52)) = 0x19;
    set_actor_state(requestedState & 0xFF);
    return 1;
  }
  return 0;
}


