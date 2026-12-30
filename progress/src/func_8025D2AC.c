typedef struct { u8 pad0[8]; s16 unk8; u8 padA[0x2A]; } Entry;
typedef struct { u8 pad0[6]; u8 unk6; u8 pad7[0x19]; u8 unk20; } State;
extern u8 gFreezeUpdates;
extern State gEffectState;
void queue_sprite();
s32 find_object_by_id();
void func_80232310();
void func_802387D0();
void func_8023934C();
void func_80241EF8();
void update_screen_fade();
void func_80242E68();
void func_80228CE0();
void update_screen_fade_state();
void func_8025D540();
void func_802610F4();
void func_802688E8();
void func_80268F50();
void func_80273634();
void func_80296D8C();
void func_8029FC10();
void func_802A6334();
void update_effect_nodes();
void render_frame_sprites_and_effect_overlay();
extern Entry gLevels[];
extern s32 D_8002C0F0;
extern s16 gScreenWidth;
extern s16 gScreenHeight;
extern u8 D_8002C1BD;
extern s32 gActiveModelId;
extern char D_80036AF8[];
extern s32 D_800458F0;
extern u32 *gDisplayListPosLayer0;
extern s32 gObjectList;
extern s32 gLevelId;
extern s32 D_80074BF0;
extern u8 D_8007C2E1;

typedef struct { u32 w0; u32 w1; } Gfx;
#define GFX(a, b) { Gfx *g = (*(Gfx **)&gDisplayListPosLayer0)++; g->w0 = (a); g->w1 = (b); }

void func_8025D2AC(void) {
    func_80241EF8();
    func_802387D0();
    func_802688E8();
    update_screen_fade();
    if (gFreezeUpdates == 0) {
        func_80232310(find_object_by_id(gObjectList, gActiveModelId));
    }
    if (!(D_8002C0F0 & 0x8000)) {
        if (D_8002C1BD) {
            GFX(0xE200001C, 0xC8112078);
        } else {
            GFX(0xE200001C, 0x552078);
        }
    }
    func_80273634();
    update_effect_nodes();
    if (D_800458F0 != 0 && D_8007C2E1 != 0) {
        queue_sprite(0, 0, gScreenWidth, gScreenHeight, 2, 2, D_80036AF8, 0, 0, 3, 0, 0, 0, 0xFF);
    }
    func_8023934C(D_80074BF0);
    func_802610F4(gActiveModelId);
    func_80296D8C();
    func_802A6334();
    if (gEffectState.unk6 != 0) {
        func_80228CE0();
    }
    if (gEffectState.unk20 == 0) {
        func_8029FC10();
    }
    if (D_800458F0 != 0) {
        render_frame_sprites_and_effect_overlay(0);
    }
    update_screen_fade_state();
    func_80242E68();
    if (gEffectState.unk6 == 0 && D_800458F0 == 0) {
        func_80268F50(gLevels[gLevelId].unk8);
    }
    func_8025D540();
}


