typedef struct { u8 pad0[8]; s16 unk8; u8 padA[0x2A]; } Entry;
typedef struct { u8 pad0[6]; u8 unk6; u8 pad7[0x19]; u8 unk20; } State;
extern u8 gFreezeUpdates;
extern State gEffectState;
void queue_sprite();
s32 find_object_by_id();
void collect_and_emit_active_object();
void noop_frame_phase2_hook();
void call_linked_list_callbacks();
void update_palette_cycling();
void update_screen_fade();
void update_object_records();
void draw_scrolling_text();
void update_screen_fade_state();
void handle_view_switch_buttons();
void update_active_model_actor_lists();
void draw_view_model();
void update_level_gauges();
void noop_frame_phase2_before_effects_hook();
void update_and_draw_particles();
void update_flares();
void update_spawn_nodes();
void update_effect_nodes();
void render_frame_sprites_and_effect_overlay();
extern Entry gLevels[];
extern s32 gSystemFlags;
extern s16 gScreenWidth;
extern s16 gScreenHeight;
extern u8 D_8002C1BD;
extern s32 gActiveModelId;
extern char D_80036AF8[];
extern s32 D_800458F0;
extern u32 *gDisplayListPosLayer0;
extern s32 gObjectList;
extern s32 gLevelId;
extern s32 gLevelObjectListHead;
extern u8 D_8007C2E1;

typedef struct { u32 w0; u32 w1; } Gfx;
#define GFX(a, b) { Gfx *g = (*(Gfx **)&gDisplayListPosLayer0)++; g->w0 = (a); g->w1 = (b); }

/**
 * Second phase of the per-frame update (gUpdateFlags=2 in run_frame_updates): cycles the palette,
 * draws the view/active models, updates actors, particles, spawn nodes and flares, then draws the
 * fullscreen overlay sprite and level gauges. D_800458F0 is the overlay-active flag gating the sprite,
 * overlay render and gauges; gEffectState.unk6 enables the scrolling text and suppresses gauges, and
 * unk20==0 enables flare updates. noop_frame_phase2_hook and noop_frame_phase2_before_effects_hook are empty hooks called only from
 * here.
 */
void update_frame_phase2(void) {
    update_palette_cycling();
    noop_frame_phase2_hook();
    draw_view_model();
    update_screen_fade();
    if (gFreezeUpdates == 0) {
        collect_and_emit_active_object(find_object_by_id(gObjectList, gActiveModelId));
    }
    if (!(gSystemFlags & 0x8000)) {
        if (D_8002C1BD) {
            GFX(0xE200001C, 0xC8112078);
        } else {
            GFX(0xE200001C, 0x552078);
        }
    }
    noop_frame_phase2_before_effects_hook();
    update_effect_nodes();
    if (D_800458F0 != 0 && D_8007C2E1 != 0) {
        queue_sprite(0, 0, gScreenWidth, gScreenHeight, 2, 2, D_80036AF8, 0, 0, 3, 0, 0, 0, 0xFF);
    }
    call_linked_list_callbacks(gLevelObjectListHead);
    update_active_model_actor_lists(gActiveModelId);
    update_and_draw_particles();
    update_spawn_nodes();
    if (gEffectState.unk6 != 0) {
        draw_scrolling_text();
    }
    if (gEffectState.unk20 == 0) {
        update_flares();
    }
    if (D_800458F0 != 0) {
        render_frame_sprites_and_effect_overlay(0);
    }
    update_screen_fade_state();
    update_object_records();
    if (gEffectState.unk6 == 0 && D_800458F0 == 0) {
        update_level_gauges(gLevels[gLevelId].unk8);
    }
    handle_view_switch_buttons();
}


