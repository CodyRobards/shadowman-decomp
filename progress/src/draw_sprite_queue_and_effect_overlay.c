typedef struct { u32 w0; u32 w1; } Gfx;
extern Gfx *gDisplayListPos;
void render_sprite_queue();
void reset_sprite_queue_state();
void draw_menu_wave_overlay();

/**
 * Flushes the queued sprites and resets the sprite queue for the next frame, then emits three raw RDP
 * command words and draws the menu wave overlay at the given alpha, where an alpha byte of 0 defaults
 * to fully opaque (0xFF).
 */
void draw_sprite_queue_and_effect_overlay(s32 alpha) {
    Gfx *command;
    render_sprite_queue();
    reset_sprite_queue_state();
    if ((alpha & 0xFF) == 0) {
        alpha = 0xFF;
    }
    command = gDisplayListPos++;
    command->w0 = 0xE7000000;
    command->w1 = 0;
    command = gDisplayListPos++;
    command->w0 = 0xE3000C00;
    command->w1 = 0x80000;
    command = gDisplayListPos++;
    command->w0 = 0xFC121824;
    command->w1 = 0xFF33FFFF;
    draw_menu_wave_overlay((u8)alpha, command);
}

