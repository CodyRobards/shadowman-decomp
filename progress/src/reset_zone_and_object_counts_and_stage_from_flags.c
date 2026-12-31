extern int get_object_list_heads(void);
extern int build_extra_object_id_table(void);
extern void refresh_global_stage_from_flags(void);
extern void update_level9_lift_steps_from_flags(void);
extern void init_lift_drop_other_steps_from_flags(void);
extern int gZoneTriggerCount;
extern int gObjectRecordCount;

/**
 * Stage setup for a level load: if the object list heads are loaded and the extra-object id table
 * builds successfully, it zeroes the zone-trigger and object-record counts, then refreshes the global
 * stage and the level-9 and other lift/drop step counts from the story flags and returns 1. Returns 0
 * (doing nothing) when either prerequisite fails. Called by load_level and teardown_active_game_session.
 */
int reset_zone_and_object_counts_and_stage_from_flags(void) {
    if (get_object_list_heads() != 0) {
        if (build_extra_object_id_table() != 0) {
            gZoneTriggerCount = 0;
            gObjectRecordCount = 0;
            refresh_global_stage_from_flags();
            update_level9_lift_steps_from_flags();
            init_lift_drop_other_steps_from_flags();
            return 1;
        }
    }
    return 0;
}

