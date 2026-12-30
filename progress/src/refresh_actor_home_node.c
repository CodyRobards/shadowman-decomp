typedef struct { char pad[0x24]; f32 x; f32 y; f32 z; } P;
typedef struct { s32 id; f32 x; f32 y; f32 z; char pad2[0x34 - 0x10]; } V;
typedef struct { char p0[0xC]; u16 *list; char p1[0x90 - 0x10]; u16 cur; char p2[2]; u16 count; s16 unk96; char p3[0x9E - 0x98]; s16 unk9E; char p4[2]; s16 unkA2; char p5[0xB0 - 0xA4]; f32 bx, by, bz; } S;
extern P gCamera;
extern V *gNodes;
extern S *gActor;
extern f32 fabsf(f32);
static inline V *getNode(s16 id) { return (V *) (id * sizeof(V) + (intptr_t) gNodes); }
/* Chooses the route node after the entry nearest (Manhattan distance in XZ)
 * to the camera, copies that node's position into the actor's home position,
 * and when the selection changed resets the actor's node-progress fields and
 * records the new current node. */
void refresh_actor_home_node(void)
{
  u16 *list;
  u16 selectedNodeId;
  u16 firstNodeId;
  s16 index;
  f32 min;
  f32 d;
  V *v;
  V *w;
  u16 id;
  f32 dx, dz;

  list = gActor->list;
  gActor->unk96 = 0;
  selectedNodeId = *list;

  if (list != NULL)
  {
    min = 50000.0f;
    firstNodeId = selectedNodeId;

    for (index = 0; index <= gActor->count; index++)
    {
      id = *list++; d = fabsf(gCamera.x - gNodes[(s16) id].x) + fabsf(gCamera.z - gNodes[(s16) id].z);
      if (d < min)
      {
        min = d;
        selectedNodeId = firstNodeId;
        if (index <= gActor->count - 1)
        {
          selectedNodeId = *list;
        }
        gActor->bx = gNodes[(s16) selectedNodeId].x; gActor->by = gNodes[(s16) selectedNodeId].y; gActor->bz = gNodes[(s16) selectedNodeId].z;
      }
    }
    if ((s16) selectedNodeId != gActor->cur)
    {
      gActor->unkA2 = 0;
      gActor->unk9E = 0;
      gActor->cur = selectedNodeId;
    }
  }
}
