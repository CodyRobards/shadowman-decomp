extern s8 D_8001FDF2;
extern s32 D_8002C0F8;
extern s32 D_8002C0FC;
extern u16 gScreenWidth;
extern u16 gScreenHeight;
extern s32 gFallingObjectState;
extern s32 D_80030C50;
extern s8 D_80031211;
extern s32 gFrameRawTickCount;
extern s16 D_8004DF40;
extern u8 D_8004DF48;
extern s16 D_8004E050;
extern s16 D_8004E058;
extern struct { s32 pad[3]; s32 c; } gScreenFadeState;
extern s32 gActorSpotLightActive;
extern s32 gFixedSpotLightActive;
extern f32 D_8007DB90;
void start_screen_fade(s32, s16, s8, s8, s8);
void free_texture_heap_slots_for_owner(s32);
void clear_underwater_sound_active(void);
void reset_transition_and_clear_entry_table(void);
void evict_flagged_models_and_init_acquired_table(void);
void reset_model_tables_and_start_fade_in(void);
void reset_effect_state_by_game_mode(void);
void activate_current_level(void);
void choose_area_and_start_level_entry(void);
void reset_actor_lists_and_object_types(void);
void reset_level_transition_state(void);
void activate_first_entry_of_type(s32);
void set_flag(s32);
void noop_stub_8026ED04(void);
void clear_actor_object_lookup_table(void);
void init_effect_pools_and_colors(void);

void func_8025C444(void) {
    gFixedSpotLightActive = 0;
    D_8002C0F8 = gScreenWidth;
    D_8002C0FC = gScreenHeight;
    D_8007DB90 = *(f32 *)0x209FA0;
    if (gScreenFadeState.c != 0) {
        free_texture_heap_slots_for_owner(gScreenFadeState.c);
        gScreenFadeState.c = 0;
    }
    clear_underwater_sound_active();
    clear_actor_object_lookup_table();
    gActorSpotLightActive = 0;
    gFallingObjectState = 0;
    D_8004E058 = 0;
    D_8004E050 = 0;
    D_8004DF40 = 0;
    gFixedSpotLightActive = 0;
    D_8001FDF2 = 0;
    reset_transition_and_clear_entry_table();
    reset_actor_lists_and_object_types();
    evict_flagged_models_and_init_acquired_table();
    reset_effect_state_by_game_mode();
    init_effect_pools_and_colors();
    start_level_and_place_camera();
    D_80030C50 = 0;
    reset_model_tables_and_start_fade_in();
    activate_current_level();
    choose_area_and_start_level_entry();
    call_level_reset_hook();
    reset_level_transition_state();
    set_flag(0x2E);
    set_flag(0x32);
    activate_first_entry_of_type(0);
    noop_stub_8026ED04();
    D_80031211 = 0;
    if (D_8004DF48 != 0) {
        D_8004DF48 = 0;
    }
    gFrameRawTickCount = 0;
    start_screen_fade(5, 0x19, 0, 0, 0);
}
