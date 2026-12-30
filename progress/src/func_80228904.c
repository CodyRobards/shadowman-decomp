s32 queue_sprite_rect(s32, s32, s16, s16, s32, s32, s32, s32, s32, s32, s32, s32);
void func_802255C0(void);
s32 update_and_draw_menu(void);
void func_8022AD94(s32);
s32 screen_fade_active(void);
void update_screen_fade_state(void);
void update_frame_timing(void);
void free_texture_heap_slots_for_owner(s32);
void sweep_texture_slots(s32);
void update_button_code_sequences(s32);
typedef struct { u32 w0; u32 w1; } Gfx2;
extern s16 gScreenWidth;
extern s16 gScreenHeight;
extern s32 menuAssetBase;
extern s8 gCurrentViewChanged;
extern s32 gInputHeld;
extern s32 gInputPressed;
extern s32 gCurrentView;
extern Gfx2 *gDisplayListPosLayer0;
extern u8 gGammaLut[];
extern s32 gIconIds;
extern s32 gMenuAssetRoot;
extern s32 gPreviousView;
extern u32 D_8007DB68[];

void func_80228904(void) {
    Gfx2 *temp_v0;

    update_button_code_sequences(0x10);
    update_frame_timing();
    temp_v0 = gDisplayListPosLayer0++;
    temp_v0->w0 = 0xD9FFFFFF;
    temp_v0->w1 = 0x200404;
    temp_v0 = gDisplayListPosLayer0++;
    temp_v0->w0 = 0xE200001C;
    temp_v0->w1 = 0x0F0A4000;
    queue_sprite_rect(0, 0, gScreenWidth, gScreenHeight, menuAssetBase, 0, 0, 2, gGammaLut[0x50], gGammaLut[0x50], gGammaLut[0x50], 0xFF);
    if (!(screen_fade_active() & 0xFF)) {
        if (D_8007DB68[3] & 0x7F00) {
            gInputHeld = -1;
            gInputPressed = 0;
            gCurrentViewChanged = 1;
            gCurrentView = gPreviousView;
            func_802255C0();
            func_8022AD94(gMenuAssetRoot);
            free_texture_heap_slots_for_owner(gIconIds);
            sweep_texture_slots(1);
        } else if (update_and_draw_menu() == 0) {
            D_8007DB68[3] = (D_8007DB68[3] & ~0x7F00) | 0x100;
        }
    }
    update_screen_fade_state();
}
