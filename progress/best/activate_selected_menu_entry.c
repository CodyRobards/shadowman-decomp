typedef struct { s16 unk0; u8 unk2; u8 flags; u8 pad[0x1C]; } Rec;
extern Rec gMenuEntries[];
extern u8 gMenuCursorIndex;
extern u8 gMenuLevelModeMask;
extern u8 gCurrentViewChanged;
extern void *gPendingView;
extern void *gCurrentView;
extern u8 D_0025FB78[];
extern u8 D_0025E928[];
extern u8 D_8002DB80[];
extern u8 D_8002DB90[];
extern u8 D_8002DBA0[];
extern u8 gKind4MenuEntryDesc[];
extern s8 menuActorEntry[];
void open_menu_entry_screen(void *);
void clear_menu_equip_slot(s32);
void activate_selected_menu_entry(s32 arg0)
{
  Rec *base = gMenuEntries;
  Rec *r = &base[gMenuCursorIndex];
  s32 mode;
  if (r->unk0 != -1)
  {
    if ((r->flags & 8) && (r->flags & gMenuLevelModeMask))
    {
      switch (r->unk0)
      {
        case 0: open_menu_entry_screen(D_8002DB80); return;
        case 22: open_menu_entry_screen(D_8002DB90); return;
        case 24: open_menu_entry_screen(D_8002DBA0); return;
        case 4: open_menu_entry_screen(gKind4MenuEntryDesc); return;
        case 5: case 16: case 17: case 28: return;
        case 29:
          gPendingView = D_0025FB78;
          gCurrentViewChanged = 1;
          gCurrentView = D_0025E928;
          return;
      }
    }
    mode = 0x20;
    if (!arg0) mode = 0x10;
    if (gMenuEntries[gMenuCursorIndex].flags & 8)
    {
      clear_menu_equip_slot(arg0);
      if (gMenuEntries[gMenuCursorIndex].flags & gMenuLevelModeMask)
      {
        menuActorEntry[arg0] = gMenuCursorIndex;
        gMenuEntries[gMenuCursorIndex].flags &= 0xF7;
        gMenuEntries[gMenuCursorIndex].flags |= mode;
      }
      return;
    }
  }
  clear_menu_equip_slot(arg0);
}
