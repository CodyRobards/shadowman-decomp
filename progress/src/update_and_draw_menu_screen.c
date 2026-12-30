typedef struct { u32 w0; u32 w1; } Gfx7DD0;
typedef struct {
    u8 pad0[8];
    s32 unk8;
    union {
        s32 flags;
        struct { u8 pad[3]; u8 cmd; } b;
    } u;
} S7DB68;
typedef struct { u8 pad0[4]; u16 unk4; } S31C;

#define GCMD(pkt, a, b) { Gfx7DD0 *_g = (Gfx7DD0 *)(pkt); _g->w0 = (a); _g->w1 = (b); }

void queue_sprite(s32, s32, s16, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void update_button_code_sequences(s32);
void update_frame_timing(void);
u8 screen_fade_active(void);
void update_screen_fade_state(void);
s32 update_and_draw_menu(void);
void start_screen_fade(s32, s32, s32, s32, s32);
void send_audio_sound_request(s32, s32, s32, s32);
void draw_sprite_queue_and_effect_overlay(u8);
extern u8 D_2D8010[];
extern S31C D_8000031C;
extern s16 gScreenWidth;
extern s16 gScreenHeight;
extern s8 gCurrentViewChanged;
extern u8 D_80046008[];
extern u8 *gCurrentView;
extern Gfx7DD0 *gDisplayListPos;
extern S7DB68 D_8007DB68;
extern u8 gGameMode;

/**
 * Runs one frame of the menu screen: checks the pad button-code sequences, advances frame timing, sets
 * up the RDP and queues the fullscreen background picture, then updates and draws the menu. While a
 * screen fade is running the menu is left alone; when the menu finishes, it starts the 60-tick
 * fade-out (and queues the type-4 music message unless game mode 5) and switches to fade-out mode. If
 * the effect-overlay alpha byte was set by the menu update, it flushes the sprite queue and draws the
 * overlay, then steps the screen fade state.
 */
void update_and_draw_menu_screen(void)
{
    update_button_code_sequences(1);
    update_frame_timing();
    GCMD(gDisplayListPos++, 0xE7000000, 0);
    GCMD(gDisplayListPos++, 0xD9FFFFFF, 0x200004);
    GCMD(gDisplayListPos++, 0xE2001D00, 4);
    GCMD(gDisplayListPos++, 0xE3000C00, 0x80000);
    GCMD(gDisplayListPos++, 0xFC119623, 0xFF2FFFFF);
    GCMD(gDisplayListPos++, 0xE200001C, 0x504240);
    if ((D_8007DB68.u.flags & 0x7F00) != 0x200) {
        queue_sprite(0, 0, gScreenWidth, gScreenHeight, 0x140, 0xF0, D_8007DB68.unk8 + 0x200, D_8007DB68.unk8, 0, 1, 0xFF, 0xFF, 0xFF, 0xFF);
    }
    D_8007DB68.u.b.cmd = 0;
    if (screen_fade_active() == 0) {
        if (D_8007DB68.u.flags & 0x7F00) {
            D_8000031C.unk4 = D_80046008[D_8000031C.unk4];
            gCurrentViewChanged = 1;
            gCurrentView = D_2D8010;
        } else if (update_and_draw_menu() == 0) {
            start_screen_fade(4, 0x3C, 0, 0, 0);
            if (gGameMode != 5) {
                send_audio_sound_request(0x3C, -1, 0, 0);
            }
            D_8007DB68.u.flags = (D_8007DB68.u.flags & ~0x7F00) | 0x100;
        }
    }
    if (D_8007DB68.u.b.cmd != 0) {
        draw_sprite_queue_and_effect_overlay(D_8007DB68.u.b.cmd);
    }
    update_screen_fade_state();
}

