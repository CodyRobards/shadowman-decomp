typedef struct { char pad[0x24]; f32 x; f32 y; f32 z; } P;
typedef struct { s32 id; f32 x; f32 y; f32 z; char pad2[0x34 - 0x10]; } V;
typedef struct { char p0[0xC]; u16 *list; char p1[0x90 - 0x10]; u16 cur; char p2[2]; u16 count; s16 unk96; char p3[0x9E - 0x98]; s16 unk9E; char p4[2]; s16 unkA2; char p5[0xB0 - 0xA4]; f32 bx, by, bz; } S;
extern P gCamera;
extern V *D_80036944;
extern S *gActor;
extern f32 fabsf(f32);
static inline V *getNode(s16 id) { return (V *) (id * sizeof(V) + (s32) D_80036944); }
void func_8028DFC0(void)
{
  u16 *list;
  u16 best;
  u16 first;
  s16 i;
  f32 min;
  f32 d;
  V *v;
  V *w;
  u16 id;
  f32 dx, dz;

  list = gActor->list;
  gActor->unk96 = 0;
  best = *list;
  
  if (list != NULL)
  {
    min = 50000.0f;
    first = best;
    
    for (i = 0; i <= gActor->count; i++)
    {
      id = *list++; d = fabsf(gCamera.x - D_80036944[(s16) id].x) + fabsf(gCamera.z - D_80036944[(s16) id].z);
      if (d < min)
      {
        min = d;
        best = first;
        if (i <= gActor->count - 1)
        {
          best = *list;
        }
        gActor->bx = D_80036944[(s16) best].x; gActor->by = D_80036944[(s16) best].y; gActor->bz = D_80036944[(s16) best].z;
      }
    }
    if ((s16) best != gActor->cur)
    {
      gActor->unkA2 = 0;
      gActor->unk9E = 0;
      gActor->cur = best;
    }
  }
}
