typedef struct 
{
  u8 pad0[0x24];
  f32 x;
  f32 y;
  f32 z;
} Obj918;
typedef struct 
{
  s32 unk0;
  f32 x;
  f32 y;
  f32 z;
  u8 pad[0x24];
} Ent918;
typedef struct 
{
  u8 pad[0x90];
  u16 count;
  u16 best;
} State918;
typedef struct 
{
  u8 pad[0x78];
  s32 hit;
} Col918;
extern Ent918 *gNodes;
extern Obj918 *gBody;
extern Obj918 gCamera;
extern Col918 gSweepState;
extern State918 *gActor;
extern s16 gNodeIdList[];
s32 trace_line_of_sight(f32 *, f32 *, f32, s32);
/**
 * Scan the actor's node list for the closest node, by XZ distance from the player body, that is not
 * already selected and has an unobstructed line of sight first from the player and then from the
 * camera; update the actor's best node and the distance threshold when one is found.
 */
void find_best_visible_node(void)
{
  f32 player[3];
  f32 target[3];
  f32 best;
  f32 dist;
  f32 yOff;
  f32 radius;
  s16 i;
  s16 id;
  u16 key;
  best = *((f32 *) 0x2157A4);
  key = gActor->best;
  i = 0;
  if (gActor->count >= i)
  {
    yOff = *((f32 *) 0x2157A8);
    radius = *((f32 *) 0x2157AC);
    do
    {
      id = gNodeIdList[i];
      if (id != ((s16) key))
      {
        player[0] = gBody->x;
        player[1] = gBody->y;
        player[2] = gBody->z;
        target[0] = gNodes[id].x;
        target[1] = gNodes[id].y + yOff;
        target[2] = gNodes[id].z;
        dist = __builtin_fabsf(player[0] - target[0]) + __builtin_fabsf(player[2] - target[2]);
        if (dist < best)
        {
          trace_line_of_sight(player, target, radius, 3);
          if (gSweepState.hit == 1)
          {
            player[0] = gCamera.x;
            player[1] = gCamera.y;
            player[2] = gCamera.z;
            if (1)
            {
            }
            target[0] = gNodes[id].x;
            target[1] = gNodes[id].y + yOff;
            target[2] = gNodes[id].z;
            trace_line_of_sight(player, target, radius, 3);
 do { if (gSweepState.hit == 1) { best = dist; gActor->best = id; } } while (0);
          }
        }
        do
        {
          if (1)
          {
          }
        }
        while (0);
      }
      i++;
    }
    while (gActor->count >= i);
  }
}

