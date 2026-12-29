typedef struct 
{
  u8 r;
  u8 g;
  u8 b;
  u8 a;
} MenuColor;
typedef struct 
{
  u8 unk00[2];
  u8 enabled;
  u8 statsIndex;
  u8 *labels[6];
} MenuEntry;
extern MenuColor menuTextColor;
extern u8 menuFont[];
extern u8 entryStatFormat[];
extern u8 statValueFormat[];
extern u8 statSuffix[];
extern MenuEntry menuEntries[];
extern u8 entryStats[][2];
extern u8 menuEntry0Alt;
extern u8 *menuExitLabels[];
extern u8 D_8004AE08[];
extern u8 D_8004AE18[];
extern u8 menuPreviewIcon;
extern u8 menuPreviewFlip;
extern u8 menuCursorCol;
extern u8 menuCursorRow;
extern u8 menuSelection;
extern u8 menuLanguage;
extern u16 statValue;
extern s32 menuAssetBase;
extern s32 *menuIconPal;
extern s32 menuPreviewBase;
extern s32 menuPreviewStep;
extern f32 screenScaleX;
extern f32 screenScaleY;
void func_80104980(s32, s32, s32, s32);
s32 func_801186D0(u8 *, u8 *, ...);
void func_80221CE8(u8 *, u8 *, s32, s16, u8, MenuColor, f32, f32);
void func_8021F8CC(f32, f32, f32, f32, f32, f32, s16, s16, s32, s32, u16, u16, u8, u8, u8, u8);

void drawMenuScreen(void)
{
  u8 buf[256];
  MenuColor color = menuTextColor;
  s32 item;
  s32 row;
  s32 col;
  s32 icon;
  func_8021F8CC(0.0f, 0.0f, 0.0f, 0.0f, screenScaleX, screenScaleY, 320, 240, menuAssetBase + 0x200, menuAssetBase, 0, 1, 255, 255, 255, 255);
  if (menuSelection < 17) {
    if (menuEntries[menuSelection].enabled) {
      func_80221CE8(menuFont, menuEntries[menuSelection].labels[menuLanguage], 160, 194, 2, color, 1.0f, 1.0f);
      func_801186D0(buf, entryStatFormat, entryStats[menuEntries[menuSelection].statsIndex][1]);
      func_80221CE8(menuFont, buf, 207, 188, 2, color, 1.0f, 1.0f);
      func_801186D0(buf, entryStatFormat, entryStats[menuEntries[menuSelection].statsIndex][0]);
      func_80221CE8(menuFont, buf, 220, 210, 2, color, 1.0f, 1.0f);
    }
  } else if (menuSelection == 19) {
    func_80221CE8(menuFont, menuExitLabels[menuLanguage], 160, 194, 2, color, 1.0f, 1.0f);
  }
  func_801186D0(buf, statValueFormat, statValue);
  func_80221CE8(menuFont, buf, 233, 188, 0, color, 1.0f, 1.0f);
  func_80221CE8(menuFont, statSuffix, 246, 210, 0, color, 1.0f, 1.0f);
  item = 0;
  for (row = 0; row < 5; row++) {
    for (col = 0; col < 4; col++, item++) {
      if ((u32) item >= 17) goto draw_cursor;
      if (menuEntries[item].enabled) {
        icon = item;
        if (item == 0 && menuEntry0Alt) icon = 17;
        if (item == menuSelection) {
          if (icon != menuPreviewIcon) {
            menuPreviewIcon = icon;
            if (menuPreviewFlip) menuPreviewBase -= menuPreviewStep;
            else menuPreviewBase += menuPreviewStep;
            menuPreviewFlip ^= 1;
            func_80104980(menuPreviewIcon + 0x4d, menuPreviewBase, (s32) D_8004AE08, (s32) D_8004AE18);
          }
          func_8021F8CC(184.0f, 108.0f, 0.0f, 0.0f, screenScaleX, screenScaleY, 104, 70, menuPreviewBase + 0x200, menuPreviewBase, 0, 1, 255, 255, 255, 255);
        }
        func_8021F8CC(col * 28 + 180, row * 17 + 19, 0.0f, 0.0f, screenScaleX, screenScaleY, 24, 18, menuIconPal[icon] + 0x200, menuIconPal[icon], 0, 1, 255, 255, 255, 255);
      }
    }
  }
draw_cursor:
  func_8021F8CC(menuCursorCol * 28 + 179, menuCursorRow * 17 + 17, 0.0f, 0.0f, screenScaleX, screenScaleY, 32, 20, menuIconPal[18] + 0x20, menuIconPal[18], 0, 0, 255, 255, 255, 255);
}
