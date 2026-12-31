typedef struct 
{
  u8 r;
  u8 g;
  u8 b;
  u8 a;
} MenuColor;
typedef struct 
{
  s16 id;            /* unlock flag id checked with flag_is_set when the menu is built */
  u8 enabled;        /* only drawn, and only selectable, while this is non-zero */
  u8 statsIndex;     /* row of entryStats shown beside the name */
  u8 *labels[6];     /* localized name, one per language */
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
extern u8 gMenuArchive[];
extern u8 gEntryUnpackReplyQueue[];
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
void unpack_archive_entry_sync(s32, s32, u8 *, u8 *);
s32 sprintf(u8 *, u8 *, ...);
void draw_text(u8 *, u8 *, s32, s16, u8, MenuColor, f32, f32);
void queue_sprite_quad(f32, f32, f32, f32, f32, f32, s16, s16, s32, s32, u16, u16, u8, u8, u8, u8);

/**
 * Draws the item-select menu screen: the full-screen background, the highlighted entry's localized
 * name and stat lines, the grid of unlocked item icons, the highlighted item's preview panel and the
 * selection cursor. Runs once per frame after the menu input handler has moved the cursor and updated
 * menuSelection.
 */
void draw_menu_screen(void)
{
  u8 text[256];
  MenuColor textColor = menuTextColor;
  s32 entry;
  s32 row;
  s32 col;
  s32 iconIndex;
  queue_sprite_quad(0.0f, 0.0f, 0.0f, 0.0f, screenScaleX, screenScaleY, 320, 240, menuAssetBase + 0x200, menuAssetBase, 0, 1, 255, 255, 255, 255);
  if (menuSelection < 17) {
    if (menuEntries[menuSelection].enabled) {
      draw_text(menuFont, menuEntries[menuSelection].labels[menuLanguage], 160, 194, 2, textColor, 1.0f, 1.0f);
      sprintf(text, entryStatFormat, entryStats[menuEntries[menuSelection].statsIndex][1]);
      draw_text(menuFont, text, 207, 188, 2, textColor, 1.0f, 1.0f);
      sprintf(text, entryStatFormat, entryStats[menuEntries[menuSelection].statsIndex][0]);
      draw_text(menuFont, text, 220, 210, 2, textColor, 1.0f, 1.0f);
    }
  } else if (menuSelection == 19) {
    draw_text(menuFont, menuExitLabels[menuLanguage], 160, 194, 2, textColor, 1.0f, 1.0f);
  }
  sprintf(text, statValueFormat, statValue);
  draw_text(menuFont, text, 233, 188, 0, textColor, 1.0f, 1.0f);
  draw_text(menuFont, statSuffix, 246, 210, 0, textColor, 1.0f, 1.0f);
  entry = 0;
  for (row = 0; row < 5; row++) {
    for (col = 0; col < 4; col++, entry++) {
      if ((u32) entry >= 17) goto draw_cursor;
      if (menuEntries[entry].enabled) {
        iconIndex = entry;
        if (entry == 0 && menuEntry0Alt) iconIndex = 17;
        if (entry == menuSelection) {
          if (iconIndex != menuPreviewIcon) {
            menuPreviewIcon = iconIndex;
            if (menuPreviewFlip) menuPreviewBase -= menuPreviewStep;
            else menuPreviewBase += menuPreviewStep;
            menuPreviewFlip ^= 1;
            unpack_archive_entry_sync(menuPreviewIcon + 0x4d, menuPreviewBase, gMenuArchive, gEntryUnpackReplyQueue);
          }
          queue_sprite_quad(184.0f, 108.0f, 0.0f, 0.0f, screenScaleX, screenScaleY, 104, 70, menuPreviewBase + 0x200, menuPreviewBase, 0, 1, 255, 255, 255, 255);
        }
        queue_sprite_quad(col * 28 + 180, row * 17 + 19, 0.0f, 0.0f, screenScaleX, screenScaleY, 24, 18, menuIconPal[iconIndex] + 0x200, menuIconPal[iconIndex], 0, 1, 255, 255, 255, 255);
      }
    }
  }
draw_cursor:
  queue_sprite_quad(menuCursorCol * 28 + 179, menuCursorRow * 17 + 17, 0.0f, 0.0f, screenScaleX, screenScaleY, 32, 20, menuIconPal[18] + 0x20, menuIconPal[18], 0, 0, 255, 255, 255, 255);
}
