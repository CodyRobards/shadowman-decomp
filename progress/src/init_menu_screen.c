s32 unpack_archive_entry_sync(s32, s32, s32 *, s32 *);
s32 stop_sound(s32);
s32 wait_pi_dma_done();
s32 flush_menu_backdrop_cache();
s32 send_channel_stop_message();
s32 receive_reply_is_zero(s32 *);
s32 load_relocated_archive_entry(s32 *, s32, s32);
void set_menu_entry_count(s32, s32);
s32 set_menu_level_mode();
s32 task_is_active(s32);
s32 activate_first_entry_of_type(s32);
s32 decrement_actor_instance_count(s32);
s32 invoke_callback_on_flagged_objects(s32, s32, s32 *);
s32 get_state_value(s32);
s32 flag_is_set(s32);
extern s32 D_109620;
extern u8 gLevels[];
extern s32 D_25DF9C;
extern s32 menuAssetBase;
extern s8 gCurrentViewChanged;
extern s32 gActorSlots;
extern s32 gDefaultListHead;
extern u8 gMenuEntries[];
extern s8 menuEntry0Alt;
extern s32 gEmitterSounds[2];
extern s32 gMenuArchive;
extern s32 gEntryUnpackReplyQueue;
extern s8 gUnderwaterSound;
extern s32 *gCurrentView;
extern s32 gLevelId;
extern s32 D_80074C20;
extern u8 gMenuLevelModeMask;
extern s8 D_80074C33;
extern s8 menuActorEntry[2];
extern s32 D_80074C40;
extern s8 gRemainingInstanceCounts[3];
extern s32 D_80075500[2];
extern s32 gCameraEffectSounds[2];
extern s32 D_80075F4C;
extern s32 gSaveMenuState;
/* One row of the level table gLevels (0x34 bytes); value at +8 selects the
 * menu's level mode, as set by set_menu_level_mode. */
typedef struct { u8 pad[8]; s16 value; u8 rest[0x2A]; } LevelRow;
/* One 32-byte record of the menu entry table at gMenuEntries: id identifies the
 * entry (matched against gActorSlots below), flags carries the selection marks
 * this function maintains - 0x10/0x20 for the two matched entries, 0x08 when
 * neither applies - and count is filled from game state by set_menu_entry_count.
 * The rest of the record (icon, detailType, per-language labels) is used by the
 * menu drawing code. */
typedef struct { s16 id; u8 icon; u8 flags; s16 detailType; s16 count; const char *labels[6]; } MenuEntry;
/**
 * Prepares the menu screen when it opens: it runs invoke_callback_on_flagged_objects over the
 * flagged node list and waits for the PI DMA, sends the save-menu messages
 * (receive_reply_is_zero plus send_channel_stop_message), stops the three sound-id pairs
 * (gEmitterSounds, gCameraEffectSounds and D_80075500), and requests the
 * menu's assets. It then refreshes menu state for the current level: the level
 * mode via set_menu_level_mode, entry counts from the game state via
 * set_menu_entry_count, and the two entry records whose id matches
 * gActorSlots[1] and gActorSlots[5], which get the 0x10/0x20 selection marks
 * after any older marks are folded back to flag 8. Returns nothing; the menu's
 * draw and update code reads everything set up here.
 */
void init_menu_screen(void)
{
    MenuEntry *entry;
    s32 *slots;
    s32 i;
    u8 flags;
    D_80074C40 = 0;
    invoke_callback_on_flagged_objects(gDefaultListHead, 0x10, &D_109620);
    wait_pi_dma_done();
    gUnderwaterSound = 0;
    receive_reply_is_zero(&gSaveMenuState);
    send_channel_stop_message();
    /* record 3's flags byte */
    if (D_80075F4C != 0) {
        gMenuEntries[0x63] |= 8;
    } else {
        gMenuEntries[0x63] &= 0xF7;
    }
    if (gEmitterSounds[0] != 0) {
        stop_sound(gEmitterSounds[0]);
        gEmitterSounds[0] = 0;
    }
    if (gEmitterSounds[1] != 0) {
        stop_sound(gEmitterSounds[1]);
        gEmitterSounds[1] = 0;
    }
    if (gCameraEffectSounds[0] != 0) {
        stop_sound(gCameraEffectSounds[0]);
        gCameraEffectSounds[0] = 0;
    }
    if (gCameraEffectSounds[1] != 0) {
        stop_sound(gCameraEffectSounds[1]);
        gCameraEffectSounds[1] = 0;
    }
    if (D_80075500[0] != 0) {
        stop_sound(D_80075500[0]);
        D_80075500[0] = 0;
    }
    if (D_80075500[1] != 0) {
        stop_sound(D_80075500[1]);
        D_80075500[1] = 0;
    }
    if (flag_is_set(0x20) != 0) {
        menuEntry0Alt = 1;
    } else {
        menuEntry0Alt = 0;
    }
    gCurrentViewChanged = 1;
    gCurrentView = &D_25DF9C;
    flush_menu_backdrop_cache();
    D_80074C20 = load_relocated_archive_entry(&gMenuArchive, 1, menuAssetBase + 0x12E00);
    unpack_archive_entry_sync(0x4B, menuAssetBase, &gMenuArchive, &gEntryUnpackReplyQueue);
    set_menu_level_mode();
    {
        LevelRow *row = (LevelRow *)gLevels;
        if (row[gLevelId].value == 0) {
            gMenuLevelModeMask = 1;
        } else {
            gMenuLevelModeMask = 2;
        }
    }
    if (((u32)(gLevelId - 4)) >= 0xC) {
        gMenuLevelModeMask |= 4;
    }
    if (get_state_value(8) != 0) {
        activate_first_entry_of_type(5);
    } else if (task_is_active(5) & 0xFF) {
        decrement_actor_instance_count(5);
    }
    set_menu_entry_count(5, get_state_value(8));
    set_menu_entry_count(0x1E, get_state_value(7));
    set_menu_entry_count(0x1A, get_state_value(6));
    set_menu_entry_count(0xC, get_state_value(9));
    set_menu_entry_count(0xD, get_state_value(9));
    set_menu_entry_count(0x17, gRemainingInstanceCounts[1]);
    set_menu_entry_count(0x14, gRemainingInstanceCounts[0]);
    set_menu_entry_count(1, gRemainingInstanceCounts[2]);
    i = 0;
    entry = (MenuEntry *)gMenuEntries;
    slots = &gActorSlots;
    menuActorEntry[1] = -1;
    menuActorEntry[0] = -1;
    D_80074C33 = 0;
    do {
        flags = entry[i].flags;
        if (flags & 0x30) {
            entry[i].flags = (flags & 0xCF) | 8;
        }
        if (entry[i].id == slots[1] && menuActorEntry[0] == -1) {
            menuActorEntry[0] = i;
            entry[i].flags = (entry[i].flags & 0xF7) | 0x10;
        } else if (entry[i].id == slots[5] && menuActorEntry[1] == -1) {
            menuActorEntry[1] = i;
            entry[i].flags = (entry[i].flags & 0xF7) | 0x20;
        }
        i++;
    } while (i < 0x1E);
}
