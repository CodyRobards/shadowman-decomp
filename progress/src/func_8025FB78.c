extern s32 D_25F1E8;
extern s32 menuAssetBase;
extern s8 D_8002C1BC;
extern s32 menuEntries;
extern s32 D_8004AE08;
extern s32 D_8004AE18;
extern s32 *D_80052778;
extern s32 gLevelId;
extern s32 menuIconPal;
extern s32 menuPreviewBase;
extern u32 menuPreviewStep;
extern s8 menuPreviewIcon;
extern s8 menuPreviewFlip;
extern s8 menuCursorCol;
extern s8 menuCursorRow;
extern u8 menuSelection;
extern s32 gEffectState;
extern s32 gSaveMenuState;
void func_8022B090(void);
void func_8022B588(s32 *);
void flush_menu_backdrop_cache(void);
s32 func_8022EFF4(s32 *, s32, s32);
u32 asset_length(s32 *, s32);
void func_80104980(s32, s32, s32 *, s32 *);
s32 flag_is_set(s16);
inline static u8 inline_fn(u8 arg0)
{
  return arg0;
}

void func_8025FB78(void)
{
  s8 *var_s0;
  s8 *var_s1;
  u32 var_s4;
  s32 one;
  struct Entry { u8 prefix[3]; u8 key; u8 rest[24]; } *entries;
  func_8022B090();
  func_8022B588(&gSaveMenuState);
  D_8002C1BC = 1;
  D_80052778 = &D_25F1E8;
  flush_menu_backdrop_cache();
  menuIconPal = func_8022EFF4(&D_8004AE08, 5, menuAssetBase + 0x12E00);
  var_s4 = 0;
  one = 1;
  menuPreviewIcon = 0;
  menuPreviewFlip = 0;
  menuPreviewStep = asset_length(&D_8004AE08, 0x4D);
  menuPreviewBase = menuIconPal + ((asset_length(&D_8004AE08, 5) >> 2) * 4);
  func_80104980((var_s4 = 0, 0x4D), menuPreviewBase, &D_8004AE08, &D_8004AE18);
  func_80104980(0x4C, menuAssetBase, &D_8004AE08, &D_8004AE18);
  var_s1 = (s8 *) (&gEffectState);
  var_s0 = (s8 *) (&menuEntries);
  init_entry:
  if (flag_is_set(*((s16 *) var_s0)) != 0)
  {
    var_s0[2] = one;
  }
  else
    if ((*((u8 *) (var_s1 + 0x8D))) == 0)
  {
    var_s0[2] = one;
  }
  else
  {
    var_s0[2] = 0;
  }

  next_entry:
  var_s4++;

  var_s0 += 0x1C;
  if (var_s4 < 0x11U)
  {
    goto init_entry;
  }
  if (gLevelId != 0x15)
  {
    menuSelection = *((u8 *) (((s8 *) (&gLevelId)) + 3));
    if (menuSelection >= 0x10U)
    {
      menuSelection = (*((u8 *) (((s8 *) (&gLevelId)) + 3))) - 0x10;
    }
  }
  else
  {
    menuSelection = 0;
  }
  entries = (struct Entry *) &menuEntries;
  var_s4 = 0;
  while (1)
  {
    if (entries[var_s4].key == menuSelection)
    {
      menuSelection = var_s4;
      break;
    }
    var_s4++;
    if (var_s4 >= 0x11U)
    {
      break;
    }
  }

  menuCursorCol = inline_fn(menuSelection) & 3;
  menuCursorRow = (s8) (((u8) menuSelection) >> 2);
}



