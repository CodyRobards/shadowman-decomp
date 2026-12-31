s32 random_next();
void set_current_actor(void);
s32 restore_current_actor(s32);
s32 teleport_actor_to_random_spot_short_timer();
extern ShadowmanActorBody *gBody;
extern ShadowmanActorNode *gActor;

/**
 * Prepares the current actor for a random teleport attack: lifts the
 * body by a ROM float constant, saves the body position into the actor's
 * saved/base positions, gives it a random yaw and random field values,
 * then calls the helper that teleports it forward a random distance and
 * commits the attack. Restores the previous current actor on exit.
 */
void setup_actor_random_teleport_attack(void)
{
  s32 yawRoll;
  s32 fieldD4Roll;

  set_current_actor();
  gActor->field9A = 1;
  gActor->flags44 = (s32) (gActor->flags44 | 4);
  gBody->position[1] = (f32) (gBody->position[1] + (*((f32 *) 0x215644)));
  gActor->savedPosition[0] = gBody->position[0];
  gActor->savedPosition[1] = gBody->position[1];
  gActor->savedPosition[2] = gBody->position[2];
  gActor->field94 = 0xC8;
  gActor->basePosition[0] = gBody->position[0];
  gActor->basePosition[1] = gBody->position[1];
  gActor->basePosition[2] = gBody->position[2];
  gActor->teleportRange = 0xC8;
  yawRoll = random_next(gActor);
  gBody->rotation[1] = (f32) (yawRoll % 360);
  gActor->flags44 = (s32) (gActor->flags44 & (~2));
  gActor->flags48 = (s32) (gActor->flags48 & (~0x40));
  gActor->field96 = (s16) ((random_next() & 0xFF) + 0xFF);
  gActor->attackType = 1;
  teleport_actor_to_random_spot_short_timer();
  fieldD4Roll = random_next();
  gActor->fieldD4 = (f32) ((fieldD4Roll % 511) + 0x7F);
  restore_current_actor(fieldD4Roll / 511);
}
