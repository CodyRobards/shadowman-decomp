s32 random_next();
f32 cast_downward_ray_from_body(f32, u8);

/* The actor/body fields touched here, at their offsets in the structs the
 * actor update (update_actor_state_machine) uses: the actor's state byte at +0x3B, its
 * raycast timer at +0xA4 and pitch value at +0xBC; the body's pitch at
 * +0x10 and its height at +0x28. */
typedef struct {
    u8 pad00[0x3B];
    u8 stateByte;
    u8 pad3C[0xA4 - 0x3C];
    u16 raycastTimer;
    u8 padA6[0xBC - 0xA6];
    f32 pitch;
} ActorPitchState;
typedef struct {
    u8 pad00[0x10];
    f32 pitch;
    u8 pad14[0x28 - 0x14];
    f32 posY;
} BodyPitchState;

extern BodyPitchState *gBody;
extern f32 gCameraPosY;
extern ActorPitchState *gActor;

/* Periodic ground check from the actor update: counts down the actor's
 * raycast timer and, when it expires (signed value goes negative), casts a
 * downward ray from the body (max distance from the ROM constant at
 * 0x2146C0, using the actor state byte). A valid hit closer than the max
 * (not the sentinel at 0x2146C4) selects the pitch constant at 0x2146C8;
 * otherwise the pitch constant depends on whether the body is above the
 * camera (0x2146CC vs 0x2146D0). The timer is reset to 20 + random_next()%20
 * either way. The chosen pitch is always copied to the body's pitch. */
void update_actor_body_pitch(void)
{
  s16 timer;
  f32 maxDistance;
  f32 groundDistance;
  timer = *((u16 *) (((char *) gActor) + 0xa4));
  gActor->raycastTimer = timer - 1;
  if (((s16) timer) < 0)
  {
    maxDistance = *((f32 *) 0x2146c0);
    groundDistance = cast_downward_ray_from_body(maxDistance, gActor->stateByte);
    if (((groundDistance != (*((f32 *) 0x2146c4))) && (groundDistance < maxDistance)))
    {
      gActor->pitch = *((f32 *) 0x2146c8);
      gActor->raycastTimer = (random_next() % 20) + 0x14;
    }
    else
    {
      gActor->raycastTimer = (random_next() % 20) + 0x14;
      if (gBody->posY > gCameraPosY)
      {
        gActor->pitch = *((f32 *) 0x2146cc);
      }
      else
      {
        gActor->pitch = *((f32 *) 0x2146d0);
      }
    }
  }
  gBody->pitch = gActor->pitch;
}
