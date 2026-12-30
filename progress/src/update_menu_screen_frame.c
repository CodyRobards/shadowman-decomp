s32 queue_sprite_rect(s32, s32, s16, s16, s32, s32, s32, s32, s32, s32, s32, s32);
void set_pending_other_mode_l_bit_0x40(void);
s32 update_and_draw_menu(void);
void unload_textures_for_owner(s32);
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

/**
 * Runs one frame of the menu screen opened over a snapshot of the current frame: updates button-code
 * sequences and frame timing, emits two layer-0 display-list packets, queues the fullscreen backdrop
 * texture tinted from the gamma LUT, then runs the menu unless a fade is active. If the menu flags in
 * D_8007DB68 request exit, it clears held/pressed input, restores the previous view, marks a pending
 * other-mode change, and frees the menu-root and icon texture slots before sweeping; if the menu
 * finishes instead, it sets flag 0x100. Steps the screen fade at the end.
 */
void update_menu_screen_frame(void) {
    Gfx2 *packet;

    update_button_code_sequences(0x10);
    update_frame_timing();
    packet = gDisplayListPosLayer0++;
    packet->w0 = 0xD9FFFFFF;
    packet->w1 = 0x200404;
    packet = gDisplayListPosLayer0++;
    packet->w0 = 0xE200001C;
    packet->w1 = 0x0F0A4000;
    queue_sprite_rect(0, 0, gScreenWidth, gScreenHeight, menuAssetBase, 0, 0, 2, gGammaLut[0x50], gGammaLut[0x50], gGammaLut[0x50], 0xFF);
    if (!(screen_fade_active() & 0xFF)) {
        if (D_8007DB68[3] & 0x7F00) {
            gInputHeld = -1;
            gInputPressed = 0;
            gCurrentViewChanged = 1;
            gCurrentView = gPreviousView;
            set_pending_other_mode_l_bit_0x40();
            unload_textures_for_owner(gMenuAssetRoot);
            free_texture_heap_slots_for_owner(gIconIds);
            sweep_texture_slots(1);
        } else if (update_and_draw_menu() == 0) {
            D_8007DB68[3] = (D_8007DB68[3] & ~0x7F00) | 0x100;
        }
    }
    update_screen_fade_state();
}
