typedef struct { s16 x, y, z; } V3s;
typedef struct { u16 v, b, c; } Ent;
extern V3s *gTransitionPositions;

s32 func_80225484(void *arg0, void *arg1)
{
  Ent *p;
  u16 i, j, k;
  f32 ax, ay, bx, by, cx, cy;

  p = *(Ent **)((char *)arg0 + 0x20) + *(u16 *)((char *)arg1 + 6);
  i = p->v;
  p++;
  j = p->v;
  p++;
  k = p->v;
  ax = gTransitionPositions[i].x;
  ay = gTransitionPositions[i].y;
  bx = gTransitionPositions[j].x;
  by = gTransitionPositions[j].y;
  cx = gTransitionPositions[k].x;
  cy = gTransitionPositions[k].y;
  return (bx - ax) * (cy - by) - (cx - bx) * (by - ay) >= 0.0f;
}

