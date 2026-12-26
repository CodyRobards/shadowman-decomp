typedef struct { f32 x; f32 y; f32 z; } Vec3_982C;
typedef struct { char *unk0; char *unk4; } Sub982C;
typedef struct {
  s32 unk0;
  s32 unk4;
  u8 pad8[0x18];
  Sub982C *unk20;
  u8 pad24[4];
  Sub982C sub;
} Node982C;
typedef struct { u8 pad0[0x24]; Vec3_982C vel; } Data982C;
typedef struct {
  u8 pad0[0xC];
  Node982C *node;
  u8 pad10[0xC];
  s32 sound;
  u8 pad20[0x30];
  u8 flags;
  u8 pad51[3];
  u8 pos[0xC];
  Vec3_982C vel;
  u8 pad6C[0x1C];
  f32 angle;
  u8 pad8C[4];
  f32 unk90;
  f32 unk94;
  f32 unk98;
} Obj982C;
void func_802A7CD4(Obj982C *);
s32 func_80113AD0(void);
Node982C *func_80103878(s32, s32, s32);
f32 func_8022EC3C(f32);
s32 func_80109918(void *, s32, s16);
extern Data982C D_80075568;

static inline Node982C *alloc982C(void)
{
  Node982C *p = func_80103878(0xA8, 2, 0);
  if (p != 0)
  {
    p->unk20 = &p->sub;
    p->unk20->unk0 = (char *)p + 0x30;
    p->unk20->unk4 = (char *)p + 0x6C;
    p->unk4 = 0;
    p->unk0 = 0;
  }
  return p;
}

void func_802A982C(Obj982C *c)
{
  func_802A7CD4(c);
  c->vel.x = c->unk90 = c->unk98 = 0.0f;
  c->angle = func_80113AD0() % 360;
  c->unk94 = func_8022EC3C(*(f32 *)0x216434) + *(f32 *)0x216438;
  {
    char *cursor = (char *)func_80103878(0xA8, 2, 0);
    Node982C *p;
    Sub982C *sub;
    if (cursor) {
      c->node = (Node982C *)cursor;
      p = c->node;
      cursor += 0x28;
      do { p->unk20 = (Sub982C *)cursor; } while (0);
      sub = p->unk20;
      cursor += 8;
      sub->unk0 = cursor;
      cursor += 0x3c;
      p->unk20->unk4 = cursor;
      p->unk4 = 0;
      p->unk0 = 0;
    } else c->node = 0;
  }
  if (c->flags & 2)
  {
    c->vel = D_80075568.vel;
  }
  c->sound = func_80109918(c->pos, 0x7F, *(s16 *)0x216C26);
}
