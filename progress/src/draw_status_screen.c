typedef struct 
{
  u8 r;
  u8 g;
  u8 b;
  u8 a;
} Color;
typedef struct 
{
  u8 unk0;
  u8 unk1;
} S_D_80030610;
typedef struct 
{
  u8 pad[0x14];
  s32 flags;
} S_D_80030E40;
void func_801186D0(char *, char *, ...);
void func_8021F8CC(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_80221CE8(void *, char *, s32, s32, s32, Color, f32, f32);
void set_hud_alpha(u8);
f32 func_8022A308(void *, s16);
unsigned char func_8022A358(void *, s16, f32 *, f32 *);
char *func_8025FD6C(s32);
extern u8 menuFont[];
extern u8 statsFont[];
extern Color D_2013D8;
extern char D_2013DC[];
extern char D_2013E0[];
extern f32 screenScaleX;
extern f32 screenScaleY;
extern S_D_80030610 entryStats[];
extern S_D_80030E40 D_80030E40;
extern s32 *gIconIds;
extern s32 gLevelId;
extern u16 statValue;
typedef struct 
{
  u8 pad[0x38];
  s16 unk38;
} S_func_80227E00_arg0;
inline static const f32 inline_fn()
{
  return *((const f32 *) 0x2013F4);
}

void draw_status_screen(S_func_80227E00_arg0 *arg0)
{
  S_D_80030610 *tab1;
  u8 icons[8];
  Color color;
  char buf[256];
  f32 sx;
  f32 sy;
  S_D_80030E40 *state;
  s8 count;
  s16 x;
  s16 idx;
  S_D_80030610 *entry;
  f32 f;
  f32 lim;
  f32 y;
  state = &D_80030E40;
  color = D_2013D8;
  count = 0;
  if (state->flags & 4)
  {
    count = 1;
    icons[0] = 2;
  }
  if (state->flags & 2)
  {
    icons[count++] = 1;
  }
  if (state->flags & 8)
  {
    icons[count++] = 3;
  }
  if (state->flags & 1)
  {
    icons[count++] = 0;
  }
  func_8022A358(arg0, arg0->unk38, &sx, &sy);
  f = func_8022A308(arg0, arg0->unk38) * (*((const f32 *) 0x2013E4));
  lim = *((const f32 *) 0x2013E8);
  {
    u32 t;
    if (!(lim <= f))
    {
      t = (s32) f;
    }
    else
    {
      t = ((s32) (f - lim)) | 0x80000000;
    }
    color.a = t;
  }
  if (count != 0)
  {
    x = 30;
    for (count--; count >= 0; count--)
    {
      func_8021F8CC(*((const f32 *) 0x2013EC), x, 0.0f, 0.0f, screenScaleX, screenScaleY, 32, 32, gIconIds[icons[count]] + 32, gIconIds[icons[count]], 0, 0, color.r, color.g, color.b, color.a);
      x += 36;
    }

  }
  if (gLevelId != 0x15)
  {
    y = inline_fn();
    func_8021F8CC(*((const f32 *) 0x2013F0), y, 0.0f, 0.0f, screenScaleX, screenScaleY, 32, 34, gIconIds[4] + 32, gIconIds[4], 0, 0, color.r, color.g, color.b, color.a);
    do { idx = ((s16 *) (&gLevelId))[1];
    if (idx > (16 - 1))
    {
      idx -= 16;
    }
    tab1 = entryStats;
    ;
    func_801186D0(buf, D_2013DC, (tab1 + idx)->unk1);
    func_80221CE8(statsFont, buf, 155, 50, 0, color, sx, sy);
    func_8021F8CC(*((const f32 *) 0x2013F8), y, 0.0f, 0.0f, screenScaleX, screenScaleY, 32, 32, gIconIds[5] + 32, gIconIds[5], 0, 0, color.r, color.g, color.b, color.a); } while (0);
    func_801186D0(buf, D_2013DC, (tab1 + idx)->unk0);
    func_80221CE8(statsFont, buf, 155, 70, 0, color, sx, sy);
    func_801186D0(buf, D_2013DC, statValue);
    func_80221CE8(statsFont, buf, 185, 50, 0, color, sx, sy);
    func_8021F8CC(*((const f32 *) 0x2013FC), y, 0.0f, 0.0f, screenScaleX, screenScaleY, 32, 32, gIconIds[5] + 32, gIconIds[5], 0, 0, color.r, color.g, color.b, color.a);
    func_80221CE8(statsFont, D_2013E0, 185, 70, 0, color, sx, sy);
  }
  func_80221CE8(menuFont, func_8025FD6C(gLevelId), 160, 20, 1, color, sx, sy);
  set_hud_alpha(color.a);
}


