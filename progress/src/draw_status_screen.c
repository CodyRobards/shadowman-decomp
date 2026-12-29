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

/**
 * Draws the level status screen: it queues the status icons selected by D_80030E40's flags down the
 * left column, prints the level's entryStats figures and statValue with their icons on the right, and
 * draws the level's name (func_8025FD6C) centred at the top. Everything is tinted with the widget's
 * fade alpha, which set_hud_alpha applies at the end; the stats block is skipped on level 0x15.
 */
void draw_status_screen(S_func_80227E00_arg0 *widget)
{
  S_D_80030610 *stats;
  u8 icons[8];
  Color color;
  char buf[256];
  f32 sx;
  f32 sy;
  S_D_80030E40 *state;
  s8 count;
  s16 iconY;
  s16 statRow;
  S_D_80030610 *entry;
  f32 fade;
  f32 limit;
  f32 statY;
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
  func_8022A358(widget, widget->unk38, &sx, &sy);
  fade = func_8022A308(widget, widget->unk38) * (*((const f32 *) 0x2013E4));
  limit = *((const f32 *) 0x2013E8);
  {
    u32 t;
    if (!(limit <= fade))
    {
      t = (s32) fade;
    }
    else
    {
      t = ((s32) (fade - limit)) | 0x80000000;
    }
    color.a = t;
  }
  if (count != 0)
  {
    iconY = 30;
    for (count--; count >= 0; count--)
    {
      func_8021F8CC(*((const f32 *) 0x2013EC), iconY, 0.0f, 0.0f, screenScaleX, screenScaleY, 32, 32, gIconIds[icons[count]] + 32, gIconIds[icons[count]], 0, 0, color.r, color.g, color.b, color.a);
      iconY += 36;
    }

  }
  if (gLevelId != 0x15)
  {
    statY = inline_fn();
    func_8021F8CC(*((const f32 *) 0x2013F0), statY, 0.0f, 0.0f, screenScaleX, screenScaleY, 32, 34, gIconIds[4] + 32, gIconIds[4], 0, 0, color.r, color.g, color.b, color.a);
    do { statRow = ((s16 *) (&gLevelId))[1];
    if (statRow > (16 - 1))
    {
      statRow -= 16;
    }
    stats = entryStats;
    ;
    func_801186D0(buf, D_2013DC, (stats + statRow)->unk1);
    func_80221CE8(statsFont, buf, 155, 50, 0, color, sx, sy);
    func_8021F8CC(*((const f32 *) 0x2013F8), statY, 0.0f, 0.0f, screenScaleX, screenScaleY, 32, 32, gIconIds[5] + 32, gIconIds[5], 0, 0, color.r, color.g, color.b, color.a); } while (0);
    func_801186D0(buf, D_2013DC, (stats + statRow)->unk0);
    func_80221CE8(statsFont, buf, 155, 70, 0, color, sx, sy);
    func_801186D0(buf, D_2013DC, statValue);
    func_80221CE8(statsFont, buf, 185, 50, 0, color, sx, sy);
    func_8021F8CC(*((const f32 *) 0x2013FC), statY, 0.0f, 0.0f, screenScaleX, screenScaleY, 32, 32, gIconIds[5] + 32, gIconIds[5], 0, 0, color.r, color.g, color.b, color.a);
    func_80221CE8(statsFont, D_2013E0, 185, 70, 0, color, sx, sy);
  }
  func_80221CE8(menuFont, func_8025FD6C(gLevelId), 160, 20, 1, color, sx, sy);
  set_hud_alpha(color.a);
}


