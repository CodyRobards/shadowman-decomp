extern s32 flag_is_set(s32);
extern s32 gGlobalStage;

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

