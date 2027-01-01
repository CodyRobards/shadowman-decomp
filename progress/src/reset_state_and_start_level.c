/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK clear_underwater_sound_active();                            /* extern */
M2C_UNK start_screen_fade(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK free_texture_heap_slots_for_owner(s32);                         /* extern */
M2C_UNK reset_transition_and_clear_entry_table();                            /* extern */
M2C_UNK evict_flagged_models_and_init_acquired_table();                            /* extern */
M2C_UNK reset_model_tables_and_start_fade_in();                            /* extern */
M2C_UNK reset_effect_state_by_game_mode();                            /* extern */
M2C_UNK activate_current_level();                            /* extern */
M2C_UNK choose_area_and_start_level_entry();                            /* extern */
M2C_UNK start_level_and_place_camera();                            /* extern */
M2C_UNK reset_actor_lists_and_object_types();                            /* extern */
M2C_UNK call_level_reset_hook();                            /* extern */
M2C_UNK reset_level_transition_state();                            /* extern */
M2C_UNK activate_first_entry_of_type(M2C_UNK);                     /* extern */
M2C_UNK set_flag(M2C_UNK);                     /* extern */
M2C_UNK noop_stub_8026ED04();                            /* extern */
M2C_UNK clear_actor_object_lookup_table();                            /* extern */
M2C_UNK init_effect_pools_and_colors();                            /* extern */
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
extern M2C_UNK gScreenFadeState;
extern s32 gActorSpotLightActive;
extern s32 gFixedSpotLightActive;
extern f32 D_8007DB90;

/**
 * Resets game state and starts a level: clears the spotlights and falling-object state, caches the
 * screen size, frees any lingering screen-fade image on the texture heap, resets the graphics, effect
 * and actor subsystems, then starts the level (placing the camera), sets flags 0x2E and 0x32 and fades
 * the screen in.
 */
void reset_state_and_start_level(void) {
    gFixedSpotLightActive = 0; /*reset*/
    D_8002C0F8 = (s32) gScreenWidth;
    D_8002C0FC = (s32) gScreenHeight;
    D_8007DB90 = *(f32 *)0x209FA0;
    {
        struct S59848 { u8 pad[0xC]; s32 unk_0C; } *p = (struct S59848 *)&gScreenFadeState;
        if (p->unk_0C != 0) {
            free_texture_heap_slots_for_owner(p->unk_0C);
            p->unk_0C = 0;
        }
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

