typedef struct { u32 w0; u32 w1; } Gfx;
extern Gfx *gDisplayListPos;
void render_sprite_queue();
void func_80220A84();
void func_802DB808();

void draw_sprite_queue_and_effect_overlay(s32 arg0) {
    Gfx *g;
    render_sprite_queue();
    func_80220A84();
    if ((arg0 & 0xFF) == 0) {
        arg0 = 0xFF;
    }
    g = gDisplayListPos++;
    g->w0 = 0xE7000000;
    g->w1 = 0;
    g = gDisplayListPos++;
    g->w0 = 0xE3000C00;
    g->w1 = 0x80000;
    g = gDisplayListPos++;
    g->w0 = 0xFC121824;
    g->w1 = 0xFF33FFFF;
    func_802DB808((u8)arg0, g);
}

