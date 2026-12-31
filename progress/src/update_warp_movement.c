s32 play_sound_at(void *, s32, s32);
s32 stop_sound(s32);
s32 build_yaw_matrix(f32);
s32 register_spawn_at(void *, s32);
extern s32 gYawMatrix;
inline static char *inline_fn(void *arg0)
{
  return (char *) arg0;
}

inline static char *inline_fn2()
{
  return inline_fn(&gYawMatrix) + 0;
}

inline static f32 inline_fn23()
{
  return *((f32 *) 0x202EDC);
}

/* Per-frame warp movement for an actor (entry+8). warpMode (actor+0x7A)
 * 1/2 starts warp state 1 with direction -/+1, saving the start progress
 * (warp state at actor+0x6C: state+0, progress+4, direction+8,
 * storedPos+0xC, soundId+0x20) and offsetting the actor (yaw+0x1C,
 * pos+0x24) along its yaw axis. States 2/3 play the warp sound (entry+0xC
 * sound info byte +0x28 selects 0xED vs 0xF4), advance progress by
 * 2*dt until the limit, then stop the sound, reset, and register a spawn
 * point at the stored position. */
/**
 * Per-frame warp movement for an actor: warpMode 1/2 at actor+0x7A starts warp state 1 with direction
 * -/+1, saving start progress in the warp state at actor+0x6C (state, progress, direction, stored
 * position, sound id) and offsetting the actor along its yaw axis. States 2/3 play the warp sound
 * (0xED vs 0xF4 by the entry sound-info byte), advance progress by 2*dt to the limit, then stop the
 * sound, reset, and register a spawn at the stored position.
 */
void update_warp_movement(void *entry)
{
  f32 localOffset[3];
  f32 worldOffset[3];
  s32 spawnArg;
  f32 progressLimit;
  f32 localZ;
  f32 localZ2;
  f32 localY;
  f32 localY2;
  f32 worldY;
  f32 progressNow;
  f32 newProgress;
  f32 worldX2;
  f32 worldX;
  s32 stateNow;
  void *warp;
  void *actor;
  void *spawnPos;
  actor = *((s32 **) (inline_fn(entry) + 8));
  warp = *((s32 **) (inline_fn(actor) + 0x6C));
  if (((u32) ((*((u16 *) (inline_fn(actor) + 0x7A))) - 1)) < 2U)
  {
    *((s32 *) (inline_fn(warp) + 0)) = 1;
    if (((s16) (*((u16 *) (inline_fn(actor) + 0x7A)))) == 1)
    {
      *((s32 *) (inline_fn(warp) + 8)) = -1;
    }
    else
    {
      *((s32 *) (inline_fn(warp) + 8)) = 1;
    }
    localY = inline_fn23();
    *((f32 *) (inline_fn(warp) + 4)) = *((f32 *) ((f32 *) 0x202ED8));
    localOffset[0] = 0.0f;
    localOffset[1] = 0;
    localOffset[2] = -(((*((f32 *) (inline_fn(warp) + 4))) - localY) * ((f32) (*((s32 *) (inline_fn(warp) + 8)))));
    build_yaw_matrix(*((f32 *) (inline_fn(actor) + 0x1C)));
    localY = *((f32 *) (inline_fn(localOffset) + 4));
    localZ = *((f32 *) (inline_fn(localOffset) + 8));
    worldX = ((localOffset[0] * (*((f32 *) inline_fn2()))) + (localY * (*((f32 *) (inline_fn(&gYawMatrix) + 4))))) + (localZ * (*((f32 *) (inline_fn(&gYawMatrix) + 8))));
    worldY = ((localOffset[0] * (*((f32 *) (inline_fn(&gYawMatrix) + 0xC)))) + (localY * (*((f32 *) (inline_fn(&gYawMatrix) + 0x10))))) + (localZ * (*((f32 *) (inline_fn(&gYawMatrix) + 0x14))));
    worldOffset[0] = worldX;
    worldOffset[1] = worldY;
    worldOffset[2] = ((localOffset[0] * (*((f32 *) (inline_fn(&gYawMatrix) + 0x18)))) + (localY * (*((f32 *) (inline_fn(&gYawMatrix) + 0x1C))))) + (localZ * (*((f32 *) (inline_fn(&gYawMatrix) + 0x20))));
    do
    {
      *((f32 *) (inline_fn(actor) + 0x24)) = (f32) ((*((f32 *) (inline_fn(actor) + 0x24))) + worldX);
    }
    while (0);
    *((f32 *) (inline_fn(actor) + 0x28)) = (f32) ((*((f32 *) (inline_fn(actor) + 0x28))) + worldOffset[1]);
    *((f32 *) (inline_fn(actor) + 0x2C)) = (f32) ((*((f32 *) (inline_fn(actor) + 0x2C))) + worldOffset[2]);
    *((u16 *) (inline_fn(actor) + 0x7A)) = 0U;
  }
  stateNow = *((s32 *) (inline_fn(warp) + 0));
  if (((u32) (stateNow - 2)) < 2U)
  {
    progressNow = *((f32 *) (inline_fn(warp) + 4));
    if ((*((f32 *) 0x202EE0)) < progressNow)
    {
      if (stateNow == 2)
      {
        *((s32 *) (inline_fn(warp) + 0)) = 3;
        if ((*((u8 *) (inline_fn(*((s32 **) (inline_fn(entry) + 0xC))) + 0x28))) == 1)
        {
          *((s32 *) (inline_fn(warp) + 0x20)) = play_sound_at(actor + 0x24, 0x7F, 0xED);
        }
        else
        {
          *((s32 *) (inline_fn(warp) + 0x20)) = play_sound_at(actor + 0x24, 0x7F, 0xF4);
        }
      }
      newProgress = (*((f32 *) (inline_fn(warp) + 4))) + (2.0f * gFrameDelta);
      progressLimit = *((f32 *) 0x202EE4);
      *((f32 *) (inline_fn(warp) + 4)) = newProgress;
      if (progressLimit < newProgress)
      {
        stop_sound(*((s32 *) (inline_fn(warp) + 0x20)));
        *((s32 *) (inline_fn(warp) + 0)) = 1;
        *((s32 *) (inline_fn(warp) + 0x20)) = 0;
        *((f32 *) (inline_fn(warp) + 4)) = progressLimit;
        if ((*((s32 *) (inline_fn(warp) + 8))) == (-1))
        {
          spawnPos = warp + 0xC;
          spawnArg = 1;
        }
        else
        {
          spawnPos = warp + 0xC;
          spawnArg = 2;
        }
        register_spawn_at(spawnPos, spawnArg);
      }
      localOffset[0] = 0.0f;
      localOffset[1] = 0;
      localOffset[2] = -(((*((f32 *) (inline_fn(warp) + 4))) - (*((f32 *) 0x202EE8))) * ((f32) (*((s32 *) (inline_fn(warp) + 8)))));
      build_yaw_matrix(*((f32 *) (inline_fn(actor) + 0x1C)));
      localY2 = *((f32 *) (inline_fn(localOffset) + 4));
      localZ2 = *((f32 *) (inline_fn(localOffset) + 8));
      worldX2 = ((localOffset[0] * (*((f32 *) (inline_fn(&gYawMatrix) + 0)))) + (localY2 * (*((f32 *) (inline_fn(&gYawMatrix) + 4))))) + (localZ2 * (*((f32 *) (inline_fn(&gYawMatrix) + 8))));
      worldOffset[0] = worldX2;
      worldOffset[1] = ((localOffset[0] * (*((f32 *) (inline_fn(&gYawMatrix) + 0xC)))) + (localY2 * (*((f32 *) (inline_fn(&gYawMatrix) + 0x10))))) + (localZ2 * (*((f32 *) (inline_fn(&gYawMatrix) + 0x14))));
      worldOffset[2] = ((localOffset[0] * (*((f32 *) (inline_fn(&gYawMatrix) + 0x18)))) + (localY2 * (*((f32 *) (inline_fn(&gYawMatrix) + 0x1C))))) + (localZ2 * (*((f32 *) (inline_fn(&gYawMatrix) + 0x20))));
      *((f32 *) (inline_fn(actor) + 0x24)) = (f32) (worldX2 + (*((f32 *) (inline_fn(warp) + 0xC))));
      *((f32 *) (inline_fn(actor) + 0x28)) = (f32) (worldOffset[1] + (*((f32 *) (inline_fn(warp) + 0x10))));
      *((f32 *) (inline_fn(actor) + 0x2C)) = (f32) (worldOffset[2] + (*((f32 *) (inline_fn(warp) + 0x14))));
      return;
    }
    *((f32 *) (inline_fn(warp) + 4)) = (f32) (progressNow + gFrameDelta);
  }
}
