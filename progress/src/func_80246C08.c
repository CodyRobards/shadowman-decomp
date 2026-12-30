typedef struct { u8 data[0x28]; } Entry80246C08;
typedef struct { s32 count; s32 unk4; Entry80246C08 *entries; } List80246C08;
typedef struct { u8 pad[0xC]; s16 cur; u16 flags; } Menu80246C08;

void func_802295D4(s32 *, Entry80246C08 *);
s32 update_and_draw_menu(void);
void update_frame_timing(void);
void update_input_state(void);
void func_80246D38(void);
extern s32 gInputPressed;
extern s32 gMenuState;
extern List80246C08 *gLoadedMenuObject;
extern Menu80246C08 *gCurrentMenuEntry;

void func_80246C08(void) {
    s32 mask;

    update_frame_timing();
    update_input_state();
    if (gInputPressed & 4) {
        if (--gCurrentMenuEntry->cur < 0) {
            gCurrentMenuEntry->cur = gLoadedMenuObject->count - 1;
        }
        func_802295D4(&gMenuState, &gLoadedMenuObject->entries[gCurrentMenuEntry->cur]);
    } else if (gInputPressed & 8) {
        if (++gCurrentMenuEntry->cur >= gLoadedMenuObject->count) {
            gCurrentMenuEntry->cur = 0;
        }
        func_802295D4(&gMenuState, &gLoadedMenuObject->entries[gCurrentMenuEntry->cur]);
    }
    mask = 0x2700;
    if (gCurrentMenuEntry->flags & 1) {
        mask = 0x2000;
    }
    if ((mask & gInputPressed) || update_and_draw_menu() == 0) {
        func_80246D38();
    }
}

