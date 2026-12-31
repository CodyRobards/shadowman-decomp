extern s32 flag_is_set(s32);
extern s32 gGlobalStage;

/**
 * Refreshes the global stage counter gGlobalStage from progress flags 0x84-0x89: flag 0x84 means stage
 * 6, 0x85 stage 5, down to 0x89 stage 1, and no flag means stage 0 (earlier checks win). Called during
 * zone/object reset and by try_spawn_object_particle before comparing the stage with an object's
 * required stage.
 */
void refresh_global_stage_from_flags(void) {
    gGlobalStage = 0;
    if (flag_is_set(0x84)) {
        gGlobalStage = 6;
    } else if (flag_is_set(0x85)) {
        gGlobalStage = 5;
    } else if (flag_is_set(0x86)) {
        gGlobalStage = 4;
    } else if (flag_is_set(0x87)) {
        gGlobalStage = 3;
    } else if (flag_is_set(0x88)) {
        gGlobalStage = 2;
    } else if (flag_is_set(0x89)) {
        gGlobalStage = 1;
    }
}

