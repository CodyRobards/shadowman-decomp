s32 load_level_sound_points();
s32 reset_area_entry_slot_state();
s32 lookup_texture_entry();
s32 init_face_chain_and_scale_matrix();
s32 load_level_model_asset();
s32 refresh_view_camera_matrices();
s32 insert_new_object_node();
s32 mark_texture_entry_for_reload();
s32 reset_zone_and_object_counts_and_stage_from_flags();
s32 link_zone_triggers_to_objects();
s32 load_and_spawn_zone_triggers();
s32 load_level_object_records();
s32 initialize_all_object_lists();
s32 init_viewports_and_camera_ranges();
s32 load_view_model();
s32 init_level_gauge_state(f32, f32, f32, u8);
s32 set_level_spawn_data();
s32 flag_is_set();
s32 reset_level_globals();
s32 init_level_node_graph();
s32 debug_trace_stub();
s32 set_active_model();
s32 clear_effect_overlay_flag();
s32 load_level_events();
void initialize_puzzle_objects();
void update_paired_actor_sequence();
void initialize_elevator_objects();
typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 unk9;
    s32 unkC;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    u8 pad28[0xC];
} LevelInfo;
extern const LevelInfo gLevels[];
extern char D_209F38[];
extern char D_2C0674[];
extern s32 gSystemFlags;
extern s32 gActiveModelId;
extern s32 gViewModelActive;
extern s16 gFrameCounters;
extern s32 gTextureEntries;
extern s32 gObjectList;
extern s32 D_80072CB0;
extern s32 gLevelId;
extern s32 gLevelObjectListHead;
extern char gMode1Camera[];
extern s32 D_80075510;

/**
 * Loads a level by id: records gLevelId, loads the level's resource group, model/shape, cameras and
 * optional data files (any -1 field is absent), activates the level's start model, and runs
 * level-specific setup for certain ids.
 */
void load_level(s32 levelId) {
    gLevelId = levelId;
    gTextureEntries = lookup_texture_entry(gLevels[levelId].unkC, gLevels[levelId].unk16);
    load_level_model_asset(gLevels[levelId].unkC, gLevels[levelId].unk14);
    gActiveModelId = 0;
    init_viewports_and_camera_ranges();
    refresh_view_camera_matrices(gMode1Camera);
    if (gLevels[levelId].unk10 == -1) {
        gViewModelActive = 0;
    } else {
        gViewModelActive = 1;
        load_view_model(gLevels[levelId].unkC, gLevels[levelId].unk10, gLevels[levelId].unk12);
    }
    D_80075510 = insert_new_object_node(gLevelObjectListHead, 0, 0, D_2C0674, 0x20);
    init_level_gauge_state(236.0f, 160.0f, 64.0f, gLevels[levelId].unk9);
    gFrameCounters = 2;
    if (gLevels[levelId].unk18 != -1) {
        init_level_node_graph(gLevels[levelId].unkC, gLevels[levelId].unk18);
    }
    reset_level_globals();
    reset_area_entry_slot_state();
    initialize_all_object_lists();
    reset_zone_and_object_counts_and_stage_from_flags();
    set_level_spawn_data();
    if (gLevels[levelId].unk1A != -1 && (gSystemFlags & 0x20)) {
        load_level_object_records(gLevels[levelId].unkC, gLevels[levelId].unk1A);
    }
    debug_trace_stub(D_209F38);
    if (gLevels[levelId].unk1C != -1) {
        link_zone_triggers_to_objects(gLevels[levelId].unkC, gLevels[levelId].unk1C, gLevels[levelId].unk1E);
    }
    if (gLevels[levelId].unk22 != -1) {
        link_zone_triggers_to_objects(gLevels[levelId].unkC, gLevels[levelId].unk22, gLevels[levelId].unk24);
    }
    if (gLevels[levelId].unk26 != -1) {
        load_and_spawn_zone_triggers(gLevels[levelId].unkC, gLevels[levelId].unk26);
    }
    if (gLevels[levelId].unk20 != -1) {
        load_level_events(gLevels[levelId].unkC, gLevels[levelId].unk20);
    }
    switch (gLevelId) {
    case 8:
        initialize_puzzle_objects();
        break;
    case 1:
    case 17:
        update_paired_actor_sequence(D_80072CB0);
    case 3:
    case 19:
        initialize_elevator_objects();
        break;
    }
    set_active_model(gObjectList, gLevels[levelId].unk4, 1);
    gActiveModelId = gLevels[levelId].unk4;
    load_level_sound_points();
    clear_effect_overlay_flag();
    init_face_chain_and_scale_matrix();
    switch (gLevelId) {
    case 0xC:
        if (flag_is_set(0x63)) {
            mark_texture_entry_for_reload();
        }
        break;
    case 0xE:
        if (flag_is_set(0x64)) {
            mark_texture_entry_for_reload();
        }
        break;
    }
}
