s32 send_nearby_actors_to_node(void *, f32);
extern s32 gFallingObjectState;
/**
 * Falling-object actor behaviour: takes the actor at entry+8 and its state at actor+0x6C. While
 * gFallingObjectState is active, sends nearby actors to this actor's node and advances the actor yaw
 * at +0x1C by gFrameDelta times a ROM rate constant until it reaches the saved yaw at state+4 plus a
 * ROM limit constant; while inactive it keeps state+4 synced to the current yaw.
 */
void update_falling_object_yaw(void *entry)
{
  f32 actorYaw;
  void *actor;
  void *fallState;
  actor = *((void **) (((char *) entry) + 8));
  fallState = *((void **) (((char *) actor) + 0x6C));
  if (gFallingObjectState != 0)
  {
    send_nearby_actors_to_node(actor, 90000.0f);
    actorYaw = *((f32 *) (((char *) actor) + 0x1C));
    if (actorYaw < ((*((f32 *) (((char *) fallState) + 4))) + (*((f32 *) 0x203198))))
    {
      *((f32 *) (((char *) actor) + 0x1C)) = (f32) (actorYaw + (gFrameDelta * (*((f32 *) 0x20319C))));
    }
  }
  else
  {
    *((f32 *) (((char *) fallState) + 4)) = (f32) (*((f32 *) (((char *) actor) + 0x1C)));
  }
}


