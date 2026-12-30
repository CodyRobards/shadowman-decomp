extern s32 D_8002C0F8;
extern s32 D_8002C0FC;
extern u16 gScreenWidth;
extern u16 gScreenHeight;
void set_identity_matrix(void *);
typedef struct {
  u8 pad_0[0x3C];
  u8 unk3C[0x30];
  u8 unk6C[0x6C];
  f32 unkD8;
  f32 unkDC;
  f32 x;
  f32 y;
  f32 x0;
  f32 x1;
  f32 y0;
  f32 y1;
  f32 unkF8;
  f32 w;
  f32 h;
} Rec80233E50;
void init_viewport_rect(Rec80233E50 *p, f32 ax, f32 ay, f32 bx, f32 by, f32 d, f32 e)
{
  f32 sx = (f32) D_8002C0F8 / (f32) gScreenWidth;
  f32 sy = (f32) D_8002C0FC / (f32) gScreenHeight;
  p->w = (bx - ax) * sx;
  p->h = (by - ay) * sy;
  p->x = ax * sx + p->w * *(f32 *) 0x2022F0;
  p->y = ay * sy + p->h * *(f32 *) 0x2022F0;
  p->x0 = p->x - p->w * *(f32 *) 0x2022F0;
  p->x1 = p->x + p->w * *(f32 *) 0x2022F0;
  p->y0 = p->y - p->h * *(f32 *) 0x2022F0;
  p->y1 = p->y + p->h * *(f32 *) 0x2022F0;
  p->unkD8 = d;
  p->unkF8 = e;
  set_identity_matrix(p->unk3C);
  set_identity_matrix(p->unk6C);
}
