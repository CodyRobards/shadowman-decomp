extern s32 tick_countdown_timer();
extern void set_flag(s32);
extern void mark_texture_entry_for_reload(void);
extern void invoke_callback_on_all_object_lists(s32, void *);
extern char D_25B474[];
extern s16 D_8006A9D4;
extern s32 gLevelId;

/**
 * Timer-object update reached through a table (no direct callers): when the object's state word at +8
 * is 1 and its countdown expires this tick (tick_countdown_timer reads the object from $a0), it clears
 * the s16 global at D_8006A9D4, sets flag 0x63 on level 0xC or flag 0x64 on level 0xE and marks the
 * texture entry for reload, then fires the callback at D_25B474 on every object flagged 0x10000 and
 * advances the state to 2. Always returns 1.
 */
s32 fire_timed_level_trigger(s32 *triggerObj) {
    if (triggerObj[2] == 1 && tick_countdown_timer() != 0) {
        D_8006A9D4 = 0;
        switch (gLevelId) {
        case 0xC:
            set_flag(0x63);
            mark_texture_entry_for_reload();
            break;
        case 0xE:
            set_flag(0x64);
            mark_texture_entry_for_reload();
            break;
        }
        invoke_callback_on_all_object_lists(0x10000, D_25B474);
        triggerObj[2] = 2;
    }
    return 1;
}

