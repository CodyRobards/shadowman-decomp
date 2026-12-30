typedef struct { u32 w0, w1; } GfxW;

s32 point_in_trigger_volume(f32, f32, s32);
void configure_screen_fade(s32, s32, f32, f32);
extern s32 gSystemFlags;
extern u8 D_8002C1BD;
extern u8 D_8002D2B8;
extern s32 gDefaultFadeStart;
extern f32 gDefaultFadeEnd;
extern s32 gTriggerFadeStart;
extern f32 gTriggerFadeEnd;
extern f32 gDefaultFadeColor;
extern f32 gTriggerFadeColor;
extern u16 D_8002D47A;
extern u16 D_8002D47E;
extern f32 D_002027D0;
extern GfxW *gDisplayListPosLayer0;
extern GfxW *gDisplayListPos;
extern GfxW *gDisplayListPosLayer2;
extern s32 gCurrentLevel;
extern f32 *gView;
extern u8 gCurrentFadeColor[];
extern s32 D_8006A9A0;
extern s32 gRequestedFadeMode;
extern s32 gActiveFadeMode;
extern s32 D_80075F50;
extern u8 gFreezeUpdates;

#define GFX(p, a, b) { GfxW *_g = (p)++; _g->w0 = (a); _g->w1 = (b); }

/* Per-frame screen fade update. Picks the fade parameters for this frame:
 * mode 2 with a fixed bright range when flag D_80075F50 bit 1 is set,
 * otherwise the trigger-volume parameter set when the view point is inside
 * a trigger volume, else a default set (mode from D_8006A9A0). The byte
 * flags D_8002C1BD/D_8002D2B8 record which path ran. Then, when fading is
 * enabled (gActiveFadeMode bit 0 clear, gSystemFlags bit 6 set, updates not
 * frozen), it appends display-list commands drawing a full-screen fill
 * rectangle in the fade tint (gCurrentFadeColor) over the D_8002D47A/D_8002D47E
 * bounds; otherwise it appends the commands that clear the fade. */
void update_screen_fade(void) {
    if (gCurrentLevel == 0) {
        return;
    }
    if (D_80075F50 & 2) {
        configure_screen_fade(2, 0, 2165.0f, D_002027D0);
        D_8002C1BD = 1;
    } else if (point_in_trigger_volume(gView[0], gView[1], *(s32 *)&gView[2]) != 0) {
        configure_screen_fade(gRequestedFadeMode, gTriggerFadeStart, gTriggerFadeEnd, gTriggerFadeColor);
        D_8002D2B8 = 1;
    } else {
        if (D_8006A9A0 == 1) {
            configure_screen_fade(gRequestedFadeMode, gDefaultFadeStart, gDefaultFadeEnd, gDefaultFadeColor);
        } else {
            configure_screen_fade(1, gDefaultFadeStart, gDefaultFadeEnd, gDefaultFadeColor);
        }
        D_8002D2B8 = 0;
    }
    if (!(gActiveFadeMode & 1) && (gSystemFlags & 0x40) && gFreezeUpdates == 0) {
        GFX(gDisplayListPosLayer0, 0xE3000A01, 0x100000);
        GFX(gDisplayListPosLayer0, 0xE200001C, 0xC8112230);
        GFX(gDisplayListPos, 0xE200001C, 0xC8104A50);
        GFX(gDisplayListPosLayer2, 0xE200001C, 0xC8113078);
        GFX(gDisplayListPosLayer0, 0xFC127FFF, 0xFFFFF238);
        GFX(gDisplayListPosLayer0, 0xF8000000, (gCurrentFadeColor[0] << 24) | (gCurrentFadeColor[1] << 16) | (gCurrentFadeColor[2] << 8) | 0xFF);
        GFX(gDisplayListPosLayer0, 0xDB080000, (D_8002D47A << 16) | D_8002D47E);
        GFX(gDisplayListPosLayer0, 0xD9FFFFFF, 0x210005);
        GFX(gDisplayListPosLayer0, 0xE7000000, 0);
        D_8002C1BD = 1;
        return;
    }
    D_8002C1BD = 0;
    GFX(gDisplayListPosLayer0, 0xD9FFFFFF, 0x200005);
    GFX(gDisplayListPosLayer0, 0xE200001C, 0x552230);
    GFX(gDisplayListPosLayer0, 0xFC121824, 0xFF33FFFF);
    GFX(gDisplayListPos, 0xFC121824, 0xFF33FFFF);
}
