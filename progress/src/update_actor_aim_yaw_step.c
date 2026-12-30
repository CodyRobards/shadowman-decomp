f32 yaw_between_points(f32 *, void *);
f32 absolute_yaw_difference(f32, f32);
extern u8 gWeaponInfo[];
extern u8 *gBody;
extern u8 *gActor;
/**
 * Steps an aiming actor's body yaw: computes the yaw from the actor position to the body, stores it as
 * the target yaw, picks a sign threshold from the yaw difference magnitude, and writes the weapon's
 * signed turn step (negated when the difference is below the threshold) for the aim timer to apply.
 */
void update_actor_aim_yaw_step(void)
{
  f32 actorPos[3];
  f32 bodyYaw;
  f32 yawDifference;
  f32 signThreshold;
  f32 targetYaw;
  unsigned short targetYawRaw;
  f32 zero = 0.0f;
  signThreshold = *((f32 *) 0x214468);
  actorPos[0] = *((f32 *) (gActor + 0x70));
  actorPos[1] = *((f32 *) (gActor + 0x74));
  actorPos[2] = *((f32 *) (gActor + 0x78));
  targetYawRaw = (s32) yaw_between_points(actorPos, gBody + 0x24);
  targetYaw = (f32) (targetYawRaw & 0xFFFF);
  bodyYaw = *((f32 *) (gBody + 0x1C));
  yawDifference = bodyYaw - targetYaw;
  *((s16 *) (gActor + 0x2C)) = (s16) targetYawRaw;
  if (yawDifference > zero)
  {
    signThreshold = *((f32 *) 0x21446C);
  }
  if ((*((f32 *) 0x214470)) < absolute_yaw_difference(bodyYaw, targetYaw))
  {
    signThreshold = *((f32 *) 0x214470);
    if (yawDifference > zero)
    {
      signThreshold = *((f32 *) 0x214474);
    }
  }
  *((u8 *) (gActor + 0x5C)) = gWeaponInfo[((*((u8 *) (gActor + 0x40))) * 0x6C) + 0xD];
  if ((bodyYaw - ((f32) (targetYawRaw & 0xFFFF))) < signThreshold)
  {
    *((u8 *) (gActor + 0x5C)) = -gWeaponInfo[((*((u8 *) (gActor + 0x40))) * 0x6C) + 0xD];
  }
}

