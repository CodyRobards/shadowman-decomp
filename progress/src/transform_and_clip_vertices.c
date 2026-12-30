typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
  s32 flags;
} XVtx;
typedef struct 
{
  s16 x;
  s16 y;
  s16 z;
} SVtx;
typedef struct 
{
  f32 m[3][3];
  f32 t[3];
} XMtx;
typedef struct 
{
  u8 pad0[0xCC];
  f32 sx;
  u8 padD0[4];
  f32 sy;
  u8 padD8[8];
  f32 ox;
  f32 oy;
  u8 padE8[0x1C];
  f32 aspect;
} XView;
typedef struct 
{
  u8 pad0[0x18];
  SVtx *verts;
} XModel;
extern XView *gView;
extern SVtx *gTransitionPositions;
extern XVtx *gTransitionPoints;
extern XModel *gActiveModel;
extern const f32 D_0020262C;
/**
 * Transforms `count` model vertices starting at `startIndex` by the given matrix, computes each
 * vertex's frustum clip flags against the view depth, and projects it to screen space. Returns the AND
 * of all clip flags (0 when every vertex is inside) and ORs the combined flags into *clipFlagsOut.
 */
s16 transform_and_clip_vertices(s32 arg0, XMtx *m, s32 count, u16 *arg3)
{
  s16 andF;
  u16 orF;
  s32 i;
  XVtx *out;
  SVtx *v;
  SVtx *scr;
  XView *view;
  andF = 0xFF;
  orF = 0;
  out = &gTransitionPoints[arg0];
  v = &gActiveModel->verts[arg0];
  scr = &gTransitionPositions[arg0];
  i = 0;
  if (i < count)
  {
    f32 k;
    (void)&k;
    k = *((f32 *) 0x20262C);
    do
    {
      f32 vx;
      f32 vy;
      f32 vz;
      f32 z;
      f32 s;
      s32 f;
      vx = v->x;
      vy = v->y;
      vz = v->z;
      out->x = (((vx * m->m[0][0]) + (vy * m->m[0][1])) + (vz * m->m[0][2])) + m->t[0];
      out->y = (((vx * m->m[1][0]) + (vy * m->m[1][1])) + (vz * m->m[1][2])) + m->t[1];
      z = (((vx * m->m[2][0]) + (vy * m->m[2][1])) + (vz * m->m[2][2])) + m->t[2];
      do { do { out->z = z; } while (0); } while (0);
      f = 0;
      if (z < out->x)
      {
        f = 1;
      }
      if (z < out->y)
      {
        f |= 8;
      }
      if (out->x < (-z))
      {
        f |= 2;
      }
      if (out->y < (-z))
      {
        f |= 4;
      }
      out->flags = f;
      andF &= out->flags;
      orF |= out->flags;
      view = gView;
      out->y *= view->aspect;
      s = 0.0f;
      if (!(out->z < k))
      {
        s = k / out->z;
      }
      scr->x = ((out->x * view->sx) * s) + view->ox;
      scr->y = ((out->y * view->sy) * s) + view->oy;
      scr->z = s;
      i++;
      scr++;
      v++;
      out++;
    }
    while (i < count);
  }
  *arg3 |= orF;
  return andF;
}


